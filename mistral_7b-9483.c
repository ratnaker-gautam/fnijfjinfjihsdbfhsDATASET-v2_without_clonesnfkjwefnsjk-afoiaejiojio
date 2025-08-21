//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int id;
    float bill;
} Customer;

typedef struct {
    char name[50];
    float price;
} MenuItem;

void printMenu() {
    printf("\n----- MENU -----\n");
    FILE *menuFile = fopen("menu.txt", "r");
    if (menuFile == NULL) {
        printf("Error: Unable to open menu file.\n");
        exit(1);
    }
    MenuItem item;
    while (fread(&item, sizeof(MenuItem), 1, menuFile)) {
        printf("%s: %.2f\n", item.name, item.price);
    }
    fclose(menuFile);
}

void addItem(Customer *customer, char *itemName) {
    FILE *menuFile = fopen("menu.txt", "r");
    MenuItem item;
    int found = 0;
    if (menuFile == NULL) {
        printf("Error: Unable to open menu file.\n");
        exit(1);
    }
    while (fread(&item, sizeof(MenuItem), 1, menuFile) && !found) {
        if (strcmp(item.name, itemName) == 0) {
            customer->bill += item.price;
            found = 1;
        }
    }
    fclose(menuFile);
    if (!found) {
        printf("Error: Item '%s' not found in menu.\n", itemName);
        exit(1);
    }
}

int main() {
    Customer customer;
    strcpy(customer.name, "John Doe");
    customer.id = 12345;

    printf("\nWelcome to C Cafe Billing System!\n");
    printMenu();

    while (1) {
        printf("\nEnter item name to order (or 'q' to quit): ");
        char itemName[50];
        scanf("%s", itemName);

        if (strcmp(itemName, "q") == 0) {
            break;
        }

        addItem(&customer, itemName);
        printf("Item added to bill.\n");
    }

    printf("\nName: %s\nID: %d\nTotal Bill: %.2f\n", customer.name, customer.id, customer.bill);

    return 0;
}