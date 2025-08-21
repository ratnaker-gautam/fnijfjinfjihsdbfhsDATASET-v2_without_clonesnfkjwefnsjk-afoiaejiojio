//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    char cafe_name[50];
    char address[100];
    char phone[20];
} Cafe;

void print_receipt(Cafe cafe, Item items[], int num_items) {
    printf("=====================================================\n");
    printf("Cafe Name: %s\n", cafe.cafe_name);
    printf("Address: %s\n", cafe.address);
    printf("Phone: %s\n", cafe.phone);
    printf("-----------------------------------------------------\n");
    printf("Item\t\tQuantity\tPrice\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t\t%d\t\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("-----------------------------------------------------\n");
    float total = 0;
    for (int i = 0; i < num_items; i++) {
        total += items[i].quantity * items[i].price;
    }
    printf("Total: %.2f\n", total);
    printf("=====================================================\n");
}

int main() {
    Cafe cafe = {
        .cafe_name = "The Coffee Beanery",
        .address = "123 Main Street",
        .phone = "555-1212"
    };

    Item items[] = {
        {.name = "Coffee", .quantity = 2, .price = 2.50},
        {.name = "Tea", .quantity = 1, .price = 1.50},
        {.name = "Pastry", .quantity = 1, .price = 2.00}
    };

    int num_items = sizeof(items) / sizeof(items[0]);

    print_receipt(cafe, items, num_items);

    return 0;
}