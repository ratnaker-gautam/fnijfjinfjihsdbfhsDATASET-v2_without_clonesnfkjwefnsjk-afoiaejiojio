//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 50
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
    double amount;
} item;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_items;
    item items[MAX_ITEMS];
} category;

int main() {
    char input[100];
    int choice;
    category categories[MAX_CATEGORIES];
    int num_categories = 0;

    // Initialize categories
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].num_items = 0;
    }

    // Main menu
    do {
        printf("Personal Finance Planner\n");
        printf("1. Add category\n");
        printf("2. Add item\n");
        printf("3. View categories\n");
        printf("4. View items\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter category name: ");
            scanf("%s", input);
            num_categories++;
            strcpy(categories[num_categories - 1].name, input);
            break;
        case 2:
            printf("Enter category ID: ");
            scanf("%d", &choice);
            printf("Enter item name: ");
            scanf("%s", input);
            printf("Enter item amount: ");
            scanf("%lf", &categories[choice - 1].items[categories[choice - 1].num_items].amount);
            strcpy(categories[choice - 1].items[categories[choice - 1].num_items].name, input);
            categories[choice - 1].num_items++;
            break;
        case 3:
            printf("Categories:\n");
            for (int i = 0; i < num_categories; i++) {
                printf("%d. %s\n", i + 1, categories[i].name);
            }
            break;
        case 4:
            printf("Enter category ID: ");
            scanf("%d", &choice);
            printf("Items in category %s:\n", categories[choice - 1].name);
            for (int i = 0; i < categories[choice - 1].num_items; i++) {
                printf("%s - $%.2f\n", categories[choice - 1].items[i].name, categories[choice - 1].items[i].amount);
            }
            break;
        case 5:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}