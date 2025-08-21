//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 50

typedef struct {
    char name[30];
    float price;
    int quantity;
} MenuItem;

MenuItem menu[MAX_ITEMS];
int menuCount = 0;

void addItemToMenu(const char* name, float price) {
    strcpy(menu[menuCount].name, name);
    menu[menuCount].price = price;
    menu[menuCount].quantity = 0;
    menuCount++;
}

void displayMenu() {
    printf("\nCafe Menu:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("-------------------------------------------------\n");
}

void takeOrder() {
    int choice, quantity;
    printf("Enter the number of items you wish to order (0 to finish): \n");

    while (1) {
        displayMenu();
        printf("Choose an item number (1-%d): ", menuCount);
        scanf("%d", &choice);

        if (choice <= 0) {
            break;
        }

        if (choice > menuCount) {
            printf("Invalid choice! Please choose again.\n");
            continue;
        }

        printf("Enter quantity for %s: ", menu[choice - 1].name);
        scanf("%d", &quantity);

        if (quantity < 0) {
            printf("Quantity can't be negative!\n");
            continue;
        }

        menu[choice - 1].quantity += quantity;
    }
}

float calculateTotal() {
    float total = 0.0;
    for (int i = 0; i < menuCount; i++) {
        if (menu[i].quantity > 0) {
            total += menu[i].price * menu[i].quantity;
        }
    }
    return total;
}

void generateReceipt() {
    printf("\n--- Cafe Receipt ---\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < menuCount; i++) {
        if (menu[i].quantity > 0) {
            printf("%s x%d - $%.2f\n", menu[i].name, menu[i].quantity, menu[i].price * menu[i].quantity);
        }
    }
    printf("-------------------------------------------------\n");
    float total = calculateTotal();
    printf("Total Amount: $%.2f\n", total);
    printf("Thank you for visiting!\n");
}

int main() {
    int option;

    // Adding items to menu
    addItemToMenu("Coffee", 2.50);
    addItemToMenu("Tea", 1.50);
    addItemToMenu("Sandwich", 5.00);
    addItemToMenu("Cake", 4.00);
    addItemToMenu("Pasta", 6.00);

    while (1) {
        printf("\n--- Cafe Billing System ---\n");
        printf("1. Display Menu\n");
        printf("2. Take Order\n");
        printf("3. Generate Receipt\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                displayMenu();
                break;
            case 2:
                takeOrder();
                break;
            case 3:
                generateReceipt();
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please choose again.\n");
        }
    }
    return 0;
}