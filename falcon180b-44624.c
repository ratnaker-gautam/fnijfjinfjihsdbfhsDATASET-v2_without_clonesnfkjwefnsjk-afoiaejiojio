//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 100

typedef struct {
    char name[50];
    char address[100];
    int phone_number;
} customer;

typedef struct {
    char name[50];
    char description[100];
    float price;
    int quantity;
} item;

customer customers[MAX_CUSTOMERS];
item items[MAX_ITEMS];

int num_customers = 0;
int num_items = 0;

void add_customer() {
    printf("Enter customer name: ");
    scanf("%s", customers[num_customers].name);
    printf("Enter customer address: ");
    scanf("%s", customers[num_customers].address);
    printf("Enter customer phone number: ");
    scanf("%d", &customers[num_customers].phone_number);
    num_customers++;
}

void display_customers() {
    printf("Customer List:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("%d. %s\n", i+1, customers[i].name);
    }
}

void add_item() {
    printf("Enter item name: ");
    scanf("%s", items[num_items].name);
    printf("Enter item description: ");
    scanf("%s", items[num_items].description);
    printf("Enter item price: ");
    scanf("%f", &items[num_items].price);
    printf("Enter item quantity: ");
    scanf("%d", &items[num_items].quantity);
    num_items++;
}

void display_items() {
    printf("Item List:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d. %s\n", i+1, items[i].name);
    }
}

void search_item(char name[50]) {
    int found = 0;
    for (int i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item found:\n");
            printf("Name: %s\n", items[i].name);
            printf("Description: %s\n", items[i].description);
            printf("Price: %.2f\n", items[i].price);
            printf("Quantity: %d\n", items[i].quantity);
            found = 1;
            break;
        }
    }
    if (found == 0) {
        printf("Item not found.\n");
    }
}

int main() {
    int choice;
    while (1) {
        printf("1. Add customer\n");
        printf("2. Display customer list\n");
        printf("3. Add item\n");
        printf("4. Display item list\n");
        printf("5. Search item\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_customer();
                break;
            case 2:
                display_customers();
                break;
            case 3:
                add_item();
                break;
            case 4:
                display_items();
                break;
            case 5:
                char name[50];
                printf("Enter item name: ");
                scanf("%s", name);
                search_item(name);
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}