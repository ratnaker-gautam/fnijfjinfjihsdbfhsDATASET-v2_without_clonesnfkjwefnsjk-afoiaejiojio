//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
} expense_t;

int main() {
    int num_items = 0;
    expense_t expenses[MAX_ITEMS];

    char input[100];
    int i;
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (num_items == MAX_ITEMS) {
            printf("Error: Maximum number of items reached.\n");
            break;
        }
        if (input[0] == '\n') {
            continue;
        }
        char *token = strtok(input, " ");
        if (token == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }
        strcpy(expenses[num_items].name, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }
        strcpy(expenses[num_items].amount, token);
        num_items++;
        printf("Item added:\nName: %s\nAmount: %s\n", expenses[num_items-1].name, expenses[num_items-1].amount);
    }

    printf("\nExpenses:\n");
    for (i = 0; i < num_items; i++) {
        printf("Name: %s\nAmount: %s\n", expenses[i].name, expenses[i].amount);
    }

    return 0;
}