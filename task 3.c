#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int bookID;
    char title[50];
    char author[50];
    int copies;
};

void addBooks() {
    FILE *fp = fopen("books.dat", "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    int n, i;
    struct Book b;

    printf("How many books do you want to add? ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\nBook %d:\n", i + 1);
        printf("Enter Book ID: ");
        scanf("%d", &b.bookID);

        printf("Enter Title: ");
        scanf(" %[^\n]", b.title);

        printf("Enter Author Name: ");
        scanf(" %[^\n]", b.author);

        printf("Enter Available Copies: ");
        scanf("%d", &b.copies);

        fwrite(&b, sizeof(struct Book), 1, fp);
    }

    fclose(fp);
    printf("Books saved successfully.\n");
}

void displayBooks() {
    FILE *fp = fopen("books.dat", "rb");
    if (fp == NULL) {
        printf("Error opening file or no records exist!\n");
        return;
    }

    struct Book b;
    printf("\n--- Library Book Records ---\n");
    while (fread(&b, sizeof(struct Book), 1, fp) == 1) {
        printf("ID: %d | Title: %s | Author: %s | Copies: %d\n", b.bookID, b.title, b.author, b.copies);
    }

    fclose(fp);
}

void searchBook() {
    FILE *fp = fopen("books.dat", "rb");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    int id, found = 0;
    struct Book b;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(struct Book), 1, fp) == 1) {
        if (b.bookID == id) {
            printf("\nBook Found:\n");
            printf("ID: %d | Title: %s | Author: %s | Copies: %d\n", b.bookID, b.title, b.author, b.copies);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book with ID %d does not exist.\n", id);
    }

    fclose(fp);
}

void updateCopies() {
    FILE *fp = fopen("books.dat", "rb+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    int id, newCopies, found = 0;
    struct Book b;

    printf("Enter Book ID to update: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(struct Book), 1, fp) == 1) {
        if (b.bookID == id) {
            printf("Current copies: %d\n", b.copies);
            printf("Enter new number of available copies: ");
            scanf("%d", &newCopies);

            b.copies = newCopies;
            fseek(fp, -(long)sizeof(struct Book), SEEK_CUR);
            fwrite(&b, sizeof(struct Book), 1, fp);
            
            printf("Copies updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book with ID %d does not exist.\n", id);
    }

    fclose(fp);
}

void deleteBook() {
    FILE *fp = fopen("books.dat", "rb");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error creating temp file!\n");
        fclose(fp);
        return;
    }

    int id, found = 0;
    struct Book b;

    printf("Enter Book ID to delete: ");
    scanf("%d", &id);

    while (fread(&b, sizeof(struct Book), 1, fp) == 1) {
        if (b.bookID == id) {
            found = 1;
        } else {
            fwrite(&b, sizeof(struct Book), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat", "books.dat");

    if (found) {
        printf("Book record deleted successfully.\n");
    } else {
        printf("Book with ID %d does not exist.\n", id);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Library Menu ===\n");
        printf("1. Add Book Records\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Update Available Copies\n");
        printf("5. Delete Book Record\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBooks();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                searchBook();
                break;
            case 4:
                updateCopies();
                break;
            case 5:
                deleteBook();
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid option!\n");
        }
    }
    return 0;
}
