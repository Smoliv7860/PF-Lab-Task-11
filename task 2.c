#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void addRecord(){
    FILE *fp=fopen("lostfound.txt","a");
    if(fp==NULL){
        printf("Could not open file!\n");
        return;
    }

    char item[50],location[50],contactID[20];
    int count,i;

    printf("How many records to add? ");
    scanf("%d",&count);

    for(i=0;i<count;i++){
        printf("\nRecord %d:\n",i+1);
        printf("Enter item name: ");
        scanf(" %[^\n]",item);
        printf("Enter location: ");
        scanf(" %[^\n]",location);
        printf("Enter student contact ID: ");
        scanf(" %[^\n]",contactID);

        fprintf(fp, "%s|%s|%s\n", item, location, contactID);
    }

    fclose(fp);
    printf("Records added!\n");
}

void displayRecords(){
    FILE *fp = fopen("lostfound.txt", "r");
    if (fp == NULL){
        printf("No records found or error opening file.\n");
        return;
    }

    char item[50], location[50], contactID[20];
    printf("\n--- All Lost & Found Records ---\n");
    while(fscanf(fp, " %[^|]|%[^|]|%[^\n]", item, location, contactID) == 3) {
        printf("Item: %s | Location: %s | Contact ID: %s\n", item, location, contactID);
    }

    fclose(fp);
}

void searchRecord(){
    FILE *fp = fopen("lostfound.txt", "r");
    if(fp == NULL){
        printf("Error opening file!\n");
        return;
    }

    char searchName[50], item[50], location[50], contactID[20];
    int found = 0;

    printf("Enter item name to search: ");
    scanf(" %[^\n]", searchName);

    while(fscanf(fp, " %[^|]|%[^|]|%[^\n]", item, location, contactID) == 3) {
        if (strcmp(item, searchName) == 0) {
            printf("Record Found -> Item: %s | Location: %s | Contact ID: %s\n", item, location, contactID);
            found = 1;
        }
    }

    if (!found) {
        printf("No matching record found for '%s'.\n", searchName);
    }

    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n1. Add New Records\n");
        printf("2. Display All Records\n");
        printf("3. Search by Item Name\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRecord();
                break;
            case 2:
                displayRecords();
                break;
            case 3:
                searchRecord();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
