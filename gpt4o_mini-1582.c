//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_CUSTOMERS 50
#define NAME_LENGTH 30
#define ITEM_NAME_LENGTH 20

typedef struct {
    char name[ITEM_NAME_LENGTH];
    float price;
} MenuItem;

typedef struct {
    char customerName[NAME_LENGTH];
    int order[MAX_ITEMS];
    int itemCount;
} CustomerOrder;

MenuItem menu[MAX_ITEMS];
CustomerOrder customers[MAX_CUSTOMERS];
int menuCount = 0;
int customerCount = 0;

void initializeMenu() {
    strcpy(menu[0].name, "Espresso");
    menu[0].price = 2.0;
    
    strcpy(menu[1].name, "Latte");
    menu[1].price = 3.5;
    
    strcpy(menu[2].name, "Cappuccino");
    menu[2].price = 3.0;
    
    strcpy(menu[3].name, "Mocha");
    menu[3].price = 3.75;

    // Add more items as needed
    
    menuCount = 4; // Update to the number of menu items
}

void displayMenu() {
    printf("\n--- Menu ---\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("------------------\n");
}

void takeOrder() {
    if (customerCount >= MAX_CUSTOMERS) {
        printf("Customer limit reached!\n");
        return;
    }
    
    CustomerOrder order;
    order.itemCount = 0;

    printf("Enter customer's name: ");
    fgets(order.customerName, NAME_LENGTH, stdin);
    order.customerName[strcspn(order.customerName, "\n")] = 0; // Remove newline

    int choice;
    while (1) {
        displayMenu();
        printf("Select an item by number (0 to finish): ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice > menuCount || choice < 1) {
            printf("Invalid choice. Try again.\n");
            continue;
        }
        order.order[order.itemCount++] = choice - 1; // Store index of item
    }

    customers[customerCount++] = order; // Add order to customer list
    printf("Order taken for %s!\n", order.customerName);
}

void generateBill() {
    for (int i = 0; i < customerCount; i++) {
        CustomerOrder order = customers[i];
        float total = 0.0;

        printf("\n--- Bill for %s ---\n", order.customerName);
        for (int j = 0; j < order.itemCount; j++) {
            int itemIndex = order.order[j];
            printf("%s - $%.2f\n", menu[itemIndex].name, menu[itemIndex].price);
            total += menu[itemIndex].price;
        }
        printf("Total: $%.2f\n", total);
        printf("-----------------------\n");
    }
}

int main() {
    initializeMenu();
    
    int choice;
    do {
        printf("\n--- Cafe Billing System ---\n");
        printf("1. Take Order\n");
        printf("2. Generate Bill\n");
        printf("3. Exit\n");
        printf("---------------------------\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline after scanf
        
        switch (choice) {
            case 1:
                takeOrder();
                break;
            case 2:
                generateBill();
                break;
            case 3:
                printf("Thank you for using the Cafe Billing System!\n");
                break;
            default:
                printf("Invalid option. Please select again.\n");
        }
    } while (choice != 3);
    
    return 0;
}