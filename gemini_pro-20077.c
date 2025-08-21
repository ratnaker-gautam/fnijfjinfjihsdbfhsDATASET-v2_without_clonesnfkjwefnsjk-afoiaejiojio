//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Meddy, the Medical Store Management System that heals your code's ailments

// Declare the medicine inventory
typedef struct {
    char name[50];
    float price;
    int quantity;
} Medicine;
Medicine med[1000];
int count = 0;

// Main Menu - the gateway to Meddy's services
void mainMenu() {
    int choice;
    do {
        // Display menu options
        printf("\n***** Welcome to Meddy, the All-in-One Medical Store Management System *****\n");
        printf("1. Add Medicine\n2. Search Medicine\n3. Display Inventory\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Handle user choice
        switch (choice) {
            case 1: addMedicine(); break;
            case 2: searchMedicine(); break;
            case 3: displayInventory(); break;
            case 4: exit(0);
            default: printf("Invalid choice! Please enter a number between 1 and 4.\n");
        }
    } while (choice != 4);
}

// Add Medicine to the Inventory - a symphony of data entry
void addMedicine() {
    // Gather medicine details
    printf("\n***** Adding a New Medicine *****\n");
    printf("Enter medicine name: ");
    scanf(" %[^\n]%*c", med[count].name);
    printf("Enter medicine price: ");
    scanf("%f", &med[count].price);
    printf("Enter medicine quantity: ");
    scanf("%d", &med[count].quantity);

    // Welcome the new medicine to the inventory
    printf("Medicine '%s' added successfully!\n", med[count].name);
    count++;
}

// Search Medicine - a detective's quest for data
void searchMedicine() {
    char name[50];
    int found = 0;

    // Obtain the medicine name to search for
    printf("\n***** Searching for Medicine *****\n");
    printf("Enter medicine name: ");
    scanf(" %[^\n]%*c", name);

    // Commence the search
    for (int i = 0; i < count; i++) {
        if (strcmp(med[i].name, name) == 0) {
            // Medicine found! Display its details
            printf("Medicine '%s' found!\n", med[i].name);
            printf("Price: %f\n", med[i].price);
            printf("Quantity: %d\n", med[i].quantity);
            found = 1;
            break;
        }
    }

    // Search inconclusive? Inform the user
    if (!found) {
        printf("Medicine '%s' not found.\n", name);
    }
}

// Display Inventory - a treasure trove of medical supplies
void displayInventory() {
    // Showcase the inventory's contents
    printf("\n***** Current Inventory *****\n");
    printf("Name\t\tPrice\tQuantity\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t\t%f\t%d\n", med[i].name, med[i].price, med[i].quantity);
    }
}

// Embark on the adventure of medical management with Meddy!
int main() {
    mainMenu();
    return 0;
}