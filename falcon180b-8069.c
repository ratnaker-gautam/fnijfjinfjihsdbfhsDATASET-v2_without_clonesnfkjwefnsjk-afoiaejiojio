//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESCRIPTION_LEN 100
#define MAX_PRICE 1000000

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESCRIPTION_LEN];
    double price;
} Item;

int num_items = 0;
Item items[MAX_ITEMS];

void add_item(char *name, char *description, double price) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);
    items[num_items].price = price;
    num_items++;
}

void print_menu() {
    printf("Welcome to our Cafe!\n");
    printf("Please choose an item from the menu:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s - $%.2f - %s\n", i+1, items[i].name, items[i].price, items[i].description);
    }
}

void place_order(int item_num) {
    if (item_num < 1 || item_num > num_items) {
        printf("Invalid item number.\n");
        return;
    }
    printf("You have ordered: %s\n", items[item_num-1].name);
    printf("Total cost: $%.2f\n", items[item_num-1].price);
}

int main() {
    add_item("Red Rose", "A beautiful red rose for your loved one.", 10.00);
    add_item("Chocolates", "A box of delicious chocolates.", 20.00);
    add_item("Wine", "A bottle of fine wine.", 50.00);
    add_item("Diamond Ring", "A sparkling diamond ring for your special someone.", 1000.00);

    int choice;
    while (1) {
        print_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        place_order(choice);
        printf("\nDo you want to order something else? (y/n): ");
        char answer;
        scanf(" %c", &answer);
        if (tolower(answer)!= 'y') {
            break;
        }
    }

    return 0;
}