//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    char name[50];
    float amount;
    int date;
} expense;

int main() {
    int choice, i, n;
    expense e[100];
    float total = 0.0;

    //initialize all expenses to zero
    for (i = 0; i < 100; i++) {
        e[i].amount = 0.0;
    }

    //menu-driven program
    do {
        printf("\n\n");
        printf("enter 1 to add an expense\n");
        printf("enter 2 to view expenses\n");
        printf("enter 3 to calculate total expenses\n");
        printf("enter 4 to exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: //add an expense
                printf("enter expense name: ");
                scanf("%s", &e[n].name);
                printf("enter expense amount: ");
                scanf("%f", &e[n].amount);
                printf("enter expense date (dd/mm/yyyy): ");
                scanf("%d", &e[n].date);
                n++;
                break;

            case 2: //view expenses
                printf("\n\nexpense name\texpense amount\texpense date\n");
                for (i = 0; i < n; i++) {
                    printf("%s\t%.2f\t%d\n", e[i].name, e[i].amount, e[i].date);
                }
                break;

            case 3: //calculate total expenses
                for (i = 0; i < n; i++) {
                    total += e[i].amount;
                }
                printf("\ntotal expenses: $%.2f\n", total);
                break;

            case 4: //exit
                printf("\n\nthank you for using the expense tracker!\n");
                break;

            default: //invalid choice
                printf("invalid choice! please try again.\n");
        }

    } while (choice!= 4);

    return 0;
}