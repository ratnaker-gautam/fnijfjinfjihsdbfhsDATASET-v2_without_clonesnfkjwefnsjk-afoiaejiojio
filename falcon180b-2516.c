//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_ITEMS 100
#define MAX_CHAR 50

typedef struct {
    char name[MAX_CHAR];
    float amount;
} item;

typedef struct {
    char name[MAX_CHAR];
    int count;
    item items[MAX_ITEMS];
} category;

category categories[MAX_CATEGORIES];
int category_count;

void add_category(char* name) {
    strcpy(categories[category_count].name, name);
    categories[category_count].count = 0;
    category_count++;
}

int get_category_index(char* name) {
    for (int i = 0; i < category_count; i++) {
        if (strcmp(categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_item(int category_index, char* name, float amount) {
    strcpy(categories[category_index].items[categories[category_index].count].name, name);
    categories[category_index].items[categories[category_index].count].amount = amount;
    categories[category_index].count++;
}

void print_categories() {
    for (int i = 0; i < category_count; i++) {
        printf("%s (%d items)\n", categories[i].name, categories[i].count);
    }
}

void print_items(int category_index) {
    for (int i = 0; i < categories[category_index].count; i++) {
        printf("%s: $%.2f\n", categories[category_index].items[i].name, categories[category_index].items[i].amount);
    }
}

int main() {
    add_category("Groceries");
    add_category("Entertainment");
    add_category("Clothing");

    add_item(0, "Milk", 3.99);
    add_item(0, "Bread", 2.50);
    add_item(0, "Eggs", 1.99);

    add_item(1, "Movie Ticket", 10.00);
    add_item(1, "Video Game", 60.00);

    add_item(2, "Shirt", 20.00);
    add_item(2, "Pants", 30.00);

    print_categories();

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 0:
            print_items(0);
            break;
        case 1:
            print_items(1);
            break;
        case 2:
            print_items(2);
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}