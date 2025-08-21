//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct expense {
    char name[50];
    float amount;
    int date;
};

void add_expense(struct expense *expenses, int *num_expenses) {
    printf("Enter expense name: ");
    scanf("%s", expenses[*num_expenses].name);
    printf("Enter expense amount: ");
    scanf("%f", &expenses[*num_expenses].amount);
    printf("Enter expense date (YYYYMMDD): ");
    scanf("%d", &expenses[*num_expenses].date);
    (*num_expenses)++;
}

void display_expenses(struct expense *expenses, int num_expenses) {
    printf("Name\tAmount\tDate\n");
    for(int i=0; i<num_expenses; i++) {
        printf("%s\t%.2f\t%d\n", expenses[i].name, expenses[i].amount, expenses[i].date);
    }
}

void search_expenses(struct expense *expenses, int num_expenses, char *keyword) {
    printf("Search results:\n");
    for(int i=0; i<num_expenses; i++) {
        if(strstr(expenses[i].name, keyword)) {
            printf("%s\t%.2f\t%d\n", expenses[i].name, expenses[i].amount, expenses[i].date);
        }
    }
}

int main() {
    struct expense expenses[100];
    int num_expenses = 0;

    add_expense(expenses, &num_expenses);
    while(1) {
        printf("1. Add expense\n2. Display expenses\n3. Search expenses\n4. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                add_expense(expenses, &num_expenses);
                break;
            case 2:
                display_expenses(expenses, num_expenses);
                break;
            case 3:
                char keyword[50];
                printf("Enter search keyword: ");
                scanf("%s", keyword);
                search_expenses(expenses, num_expenses, keyword);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}