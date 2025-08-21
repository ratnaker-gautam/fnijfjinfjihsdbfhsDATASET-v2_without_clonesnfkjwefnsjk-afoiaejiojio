//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEMS 100
#define MAX_WEIGHT 100.0
#define DISCOUNT_THRESHOLD 100.0

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    float price;
    float weight;
} Item;

Item items[MAX_ITEMS];
int num_items = 0;
float total = 0.0;
float discount = 0.0;

void add_item(char *name, float price, float weight) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    items[num_items].price = price;
    items[num_items].weight = weight;
    num_items++;
}

void scan_item(char *name) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            total += items[i].price;
            total += items[i].price * items[i].weight; // Add weight price
            break;
        }
    }
}

void print_receipt() {
    printf("\n--- RECEIPT ---\n");
    printf("Total: %.2f\n", total);

    if (total > DISCOUNT_THRESHOLD) {
        discount = total * 0.05; // 5% discount
        total -= discount;
        printf("Discount: %.2f\n", discount);
    }

    printf("----------------------\n");
    printf("| ITEM          | PRICE |\n");
    printf("----------------------\n");

    for (int i = 0; i < num_items; i++) {
        printf("| %-20s   | %.2f |\n", items[i].name, items[i].price);
    }

    printf("----------------------\n");
    printf("| Subtotal:  | %.2f |\n", total - discount);
    printf("| Discount:  | %.2f |\n", discount);
    printf("| Total:     | %.2f |\n", total);
}

int main() {
    add_item("Apple", 0.5, 0.1);
    add_item("Banana", 0.3, 0.2);
    add_item("Orange", 0.7, 0.3);

    scan_item("Apple");
    scan_item("Banana");
    scan_item("Apple");
    scan_item("Orange");
    scan_item("Banana");

    print_receipt();

    return 0;
}