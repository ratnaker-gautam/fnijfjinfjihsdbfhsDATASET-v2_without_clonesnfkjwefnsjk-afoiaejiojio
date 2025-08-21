//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
} item_t;

int main() {
    item_t items[MAX_ITEMS];
    int num_items = 0;
    char input[MAX_NAME_LEN + MAX_AMOUNT_LEN + 2];
    char *name, *amount;
    int i;

    printf("Welcome to the Expense Tracker!\n");
    printf("Please enter your expenses in the following format: name amount\n");
    printf("Type 'quit' to exit.\n");

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (strcmp(input, "quit") == 0) {
            break;
        }

        name = strtok(input, " ");
        amount = strtok(NULL, " ");

        if (name == NULL || amount == NULL) {
            printf("Invalid input. Please try again.\n");
            continue;
        }

        for (i = 0; i < num_items; i++) {
            if (strcmp(items[i].name, name) == 0) {
                printf("Duplicate entry for %s.\n", name);
                break;
            }
        }

        if (i == num_items) {
            strcpy(items[num_items].name, name);
            strcpy(items[num_items].amount, amount);
            num_items++;
        }
    }

    printf("\nExpense Summary:\n");
    printf("-----------------\n");
    printf("Total expenses: %d\n", num_items);

    for (i = 0; i < num_items; i++) {
        printf("%s: %s\n", items[i].name, items[i].amount);
    }

    return 0;
}