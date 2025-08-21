//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CATEGORIES 10

typedef struct {
    char name[50];
    float amount;
    int category;
} item;

typedef struct {
    char name[50];
    int num_items;
    item items[MAX_ITEMS];
} category;

void add_item(category* cat, item* itm) {
    cat->num_items++;
    strcpy(cat->items[cat->num_items-1].name, itm->name);
    cat->items[cat->num_items-1].amount = itm->amount;
    cat->items[cat->num_items-1].category = itm->category;
}

void print_items(category* cat) {
    int i;
    for(i=0; i<cat->num_items; i++) {
        printf("%s - $%.2f (Category %d)\n", cat->items[i].name, cat->items[i].amount, cat->items[i].category);
    }
}

int main() {
    category expenses[MAX_CATEGORIES];
    int num_categories = 0;
    int choice;
    char name[50];
    float amount;
    int category;

    do {
        printf("Personal Finance Planner\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter expense name: ");
                scanf("%s", name);
                printf("Enter expense amount: $");
                scanf("%f", &amount);
                printf("Enter expense category (1-10): ");
                scanf("%d", &category);

                if(num_categories >= MAX_CATEGORIES) {
                    printf("Error: Maximum number of categories reached.\n");
                } else {
                    strcpy(expenses[num_categories].name, name);
                    expenses[num_categories].num_items = 0;
                    num_categories++;
                }

                add_item(&expenses[category-1], &(item){.name=name,.amount=amount,.category=category});
                break;

            case 2:
                printf("Enter category number (1-10): ");
                scanf("%d", &category);

                if(category < 1 || category > num_categories) {
                    printf("Error: Invalid category number.\n");
                } else {
                    print_items(&expenses[category-1]);
                }
                break;

            case 3:
                printf("Exiting program...\n");
                break;

            default:
                printf("Error: Invalid choice.\n");
        }
    } while(choice!= 3);

    return 0;
}