//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: surprised
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

struct item{
    char name[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
};

void addItem(struct item* items, int nItems, char* name, char* amount){
    strcpy(items[nItems].name, name);
    strcpy(items[nItems].amount, amount);
    nItems++;
}

void displayItems(struct item* items, int nItems){
    printf("Expense Tracker\n");
    printf("================\n");
    for(int i=0; i<nItems; i++){
        printf("%d. %s - $%s\n", i+1, items[i].name, items[i].amount);
    }
}

int main(){
    struct item items[MAX_ITEMS];
    int nItems = 0;

    printf("Welcome to Expense Tracker!\n");
    while(1){
        printf("Enter 1 to add an expense\n");
        printf("Enter 2 to display expenses\n");
        printf("Enter 3 to exit\n");
        int choice;
        scanf("%d", &choice);

        switch(choice){
            case 1:
                //Add an expense
                char name[MAX_NAME_LEN];
                char amount[MAX_AMOUNT_LEN];
                printf("Enter the name of the expense: ");
                scanf("%s", name);
                printf("Enter the amount of the expense: ");
                scanf("%s", amount);
                addItem(items, nItems, name, amount);
                nItems++;
                break;
            case 2:
                //Display expenses
                displayItems(items, nItems);
                break;
            case 3:
                //Exit
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}