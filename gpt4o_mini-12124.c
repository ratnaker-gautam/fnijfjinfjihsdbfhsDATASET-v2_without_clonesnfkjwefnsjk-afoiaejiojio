//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: safe
#include <stdio.h>

#define MAX_ITEMS 10

typedef struct {
    char name[50];
    float price;
} MenuItem;

void displayMenu(MenuItem menu[], int size);
float calculateTotal(int selectedItems[], int quantity[], MenuItem menu[], int size);
void printBill(int selectedItems[], int quantity[], MenuItem menu[], int size, float total);

int main() {
    MenuItem menu[MAX_ITEMS] = {
        {"Coffee", 2.5},
        {"Tea", 2.0},
        {"Sandwich", 3.5},
        {"Burger", 5.0},
        {"Pasta", 6.0},
        {"Ice Cream", 2.0},
        {"Juice", 3.0},
        {"Salad", 4.0},
        {"Pizza", 8.0},
        {"Muffin", 1.5}
    };
    
    int selectedItems[MAX_ITEMS] = {0};
    int quantity[MAX_ITEMS] = {0};
    int itemCount = 0;
    char choice;
    
    printf("Welcome to the Cafe Billing System!\n");

    do {
        displayMenu(menu, MAX_ITEMS);
        printf("\nPlease select an item by number (1-%d): ", MAX_ITEMS);
        scanf("%d", &itemCount);
        
        if(itemCount < 1 || itemCount > MAX_ITEMS) {
            printf("Invalid selection. Please try again.\n");
            continue;
        }

        printf("Enter the quantity for %s: ", menu[itemCount - 1].name);
        scanf("%d", &quantity[itemCount - 1]);
        selectedItems[itemCount - 1] = itemCount;
        
        printf("Do you want to add more items? (y/n): ");
        getchar(); // clear newline from the input buffer
        scanf("%c", &choice);
    } while (choice == 'y' || choice == 'Y');
    
    float total = calculateTotal(selectedItems, quantity, menu, MAX_ITEMS);
    printBill(selectedItems, quantity, menu, MAX_ITEMS, total);
    
    printf("Thank you for visiting!\n");

    return 0;
}

void displayMenu(MenuItem menu[], int size) {
    printf("\n=== Cafe Menu ===\n");
    for(int i = 0; i < size; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

float calculateTotal(int selectedItems[], int quantity[], MenuItem menu[], int size) {
    float total = 0.0;
    for(int i = 0; i < size; i++) {
        if(selectedItems[i] != 0) {
            total += menu[selectedItems[i] - 1].price * quantity[i];
        }
    }
    return total;
}

void printBill(int selectedItems[], int quantity[], MenuItem menu[], int size, float total) {
    printf("\n=== Bill ===\n");
    for(int i = 0; i < size; i++) {
        if(selectedItems[i] != 0 && quantity[i] > 0) {
            printf("%s (x%d): $%.2f\n", menu[selectedItems[i] - 1].name, quantity[i],
                   menu[selectedItems[i] - 1].price * quantity[i]);
        }
    }
    printf("Total Amount: $%.2f\n", total);
}