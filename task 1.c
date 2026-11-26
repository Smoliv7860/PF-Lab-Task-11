#include <stdio.h>
#include <stdlib.h>

int main(){
    FILE *fp;
    int n,i;
    char desc[100];
    float amount;

    fp=fopen("expenses.txt","w");
    if(fp == NULL){
        printf("Error opening file!\n");
        return 1;
    }

    printf("How many expenses do you want to enter?");
    scanf("%d",&n);

    for (i=0;i<n;i++){
        printf("\nEnter description for expense %d: ",i+1);
        scanf(" %[^\n]",desc);
        printf("Enter amount: ");
        scanf("%f",&amount);

        fprintf(fp, "%s | %.2f\n",desc,amount);
    }

    fclose(fp);
    printf("\nAll expenses saved successfully.\n");

    // Reading back from the file using fscanf
    fp=fopen("expenses.txt","r");
    if(fp==NULL){
        printf("Error reading file!\n");
        return 1;
    }

    printf("\n--- Saved Expenses ---\n");
    while(fscanf(fp," %[^|]| %f",desc,&amount)==2){
        printf("%s- %.2f\n",desc,amount);
    }
    fclose(fp);
    return 0;
}
