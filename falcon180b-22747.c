//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUDGET_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];
} budget_item_t;

int main() {
    char input[MAX_NAME_LENGTH + MAX_AMOUNT_LENGTH + 2];
    char *name, *amount;
    int i, j, num_items;
    budget_item_t budget[MAX_BUDGET_ITEMS];

    // Initialize budget with default values
    for (i = 0; i < MAX_BUDGET_ITEMS; i++) {
        sprintf(budget[i].name, "Item %d", i + 1);
        sprintf(budget[i].amount, "0.00");
    }

    num_items = 0;

    while (1) {
        printf("Enter a budget item (name amount):\n");
        fgets(input, sizeof(input), stdin);

        if (strlen(input) == 0) {
            break;
        }

        name = strtok(input, " ");
        amount = strtok(NULL, " ");

        if (name == NULL || amount == NULL) {
            printf("Invalid input. Please enter a name and amount.\n");
            continue;
        }

        for (i = 0; i < strlen(name); i++) {
            if (!isalpha(name[i])) {
                printf("Invalid name. Please enter only letters.\n");
                break;
            }
        }

        for (i = 0; i < strlen(amount); i++) {
            if (!isdigit(amount[i]) && amount[i]!= '.') {
                printf("Invalid amount. Please enter only numbers and decimals.\n");
                break;
            }
        }

        if (i == strlen(name) && i == strlen(amount)) {
            strcpy(budget[num_items].name, name);
            strcpy(budget[num_items].amount, amount);
            num_items++;

            if (num_items >= MAX_BUDGET_ITEMS) {
                printf("Maximum number of items reached. Exiting.\n");
                break;
            }
        }
    }

    printf("\nBudget:\n");
    for (i = 0; i < num_items; i++) {
        printf("%s: $%.2f\n", budget[i].name, atof(budget[i].amount));
    }

    return 0;
}