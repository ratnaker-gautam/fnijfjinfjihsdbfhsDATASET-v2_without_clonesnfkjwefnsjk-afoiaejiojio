//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int itemCount = 0;

void initializeMenu() {
    strcpy(menu[itemCount].name, "Coffee");
    menu[itemCount].price = 2.50;
    itemCount++;
    
    strcpy(menu[itemCount].name, "Tea");
    menu[itemCount].price = 1.75;
    itemCount++;
    
    strcpy(menu[itemCount].name, "Sandwich");
    menu[itemCount].price = 4.00;
    itemCount++;
    
    strcpy(menu[itemCount].name, "Cake");
    menu[itemCount].price = 3.00;
    itemCount++;
    
    strcpy(menu[itemCount].name, "Juice");
    menu[itemCount].price = 2.25;
    itemCount++;
}

void displayMenu() {
    printf("Menu:\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void secureInput(char *input, int length) {
    fgets(input, length, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove trailing newline character
}

float processOrder() {
    float total = 0;
    int choice, quantity;

    while (1) {
        displayMenu();
        printf("Enter the item number to order (0 to finish): ");
        
        while (1) {
            char input[10];
            secureInput(input, sizeof(input));
            choice = atoi(input); // Convert input to integer
            
            if (choice >= 0 && choice <= itemCount) {
                break;
            } else {
                printf("Invalid choice. Please enter a valid item number (0 to finish): ");
            }
        }
        
        if (choice == 0) {
            break; // Exit loop when user finishes ordering
        }
        
        printf("Enter quantity for %s: ", menu[choice - 1].name);
        while (1) {
            char input[10];
            secureInput(input, sizeof(input));
            quantity = atoi(input);
            
            if (quantity > 0) {
                break; // Valid quantity
            } else {
                printf("Invalid quantity. Please enter a positive number: ");
            }
        }
        
        total += menu[choice - 1].price * quantity;
        printf("Added %d x %s to your order. Current total: $%.2f\n", quantity, menu[choice - 1].name, total);
    }
    
    return total;
}

void generateBill(float total) {
    printf("\nThank you for your order!\n");
    printf("Your total amount due: $%.2f\n", total);
    printf("Please eat responsibly, and come again!\n");
}

int main() {
    float total;

    initializeMenu();
    total = processOrder();
    generateBill(total);

    return 0;
}