//GEMINI-pro DATASET v1.0 Category: Cafe Billing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>

// Define the menu items
struct MenuItem {
    char *name;
    float price;
};

// Define the table items
struct TableItem {
    int tableNumber;
    int numCustomers;
    struct MenuItem **menuItems;
    int numMenuItems;
    float totalBill;
};

// Create the menu
struct MenuItem menuItems[] = {
    {"Coffee", 2.50},
    {"Tea", 1.50},
    {"Cake", 3.00},
    {"Pie", 4.00}
};

// Create the tables
struct TableItem tables[] = {
    {1, 2, NULL, 0, 0.0},
    {2, 4, NULL, 0, 0.0},
    {3, 6, NULL, 0, 0.0}
};

// Get the number of menu items
int getNumMenuItems() {
    return sizeof(menuItems) / sizeof(menuItems[0]);
}

// Get the number of tables
int getNumTables() {
    return sizeof(tables) / sizeof(tables[0]);
}

// Get the menu item by name
struct MenuItem *getMenuItemByName(char *name) {
    for (int i = 0; i < getNumMenuItems(); i++) {
        if (strcmp(menuItems[i].name, name) == 0) {
            return &menuItems[i];
        }
    }
    return NULL;
}

// Add a menu item to a table
void addMenuItemToTable(struct TableItem *table, struct MenuItem *menuItem) {
    table->menuItems = realloc(table->menuItems, (table->numMenuItems + 1) * sizeof(struct MenuItem *));
    table->menuItems[table->numMenuItems] = menuItem;
    table->numMenuItems++;
}

// Calculate the total bill for a table
void calculateTotalBill(struct TableItem *table) {
    table->totalBill = 0.0;
    for (int i = 0; i < table->numMenuItems; i++) {
        table->totalBill += table->menuItems[i]->price;
    }
}

// Print the menu
void printMenu() {
    printf("Menu:\n");
    for (int i = 0; i < getNumMenuItems(); i++) {
        printf("%s - $%.2f\n", menuItems[i].name, menuItems[i].price);
    }
}

// Print the tables
void printTables() {
    printf("Tables:\n");
    for (int i = 0; i < getNumTables(); i++) {
        printf("Table %d:\n", tables[i].tableNumber);
        printf("    Number of customers: %d\n", tables[i].numCustomers);
        printf("    Menu items:\n");
        for (int j = 0; j < tables[i].numMenuItems; j++) {
            printf("        %s - $%.2f\n", tables[i].menuItems[j]->name, tables[i].menuItems[j]->price);
        }
        printf("    Total bill: $%.2f\n", tables[i].totalBill);
    }
}

// Get the user's input
void getUserInput() {
    int tableNumber;
    int numCustomers;
    char menuItemName[256];

    printf("Enter the table number: ");
    scanf("%d", &tableNumber);

    printf("Enter the number of customers: ");
    scanf("%d", &numCustomers);

    printf("Enter the menu items (enter \"done\" when finished):\n");
    while (1) {
        scanf("%s", menuItemName);
        if (strcmp(menuItemName, "done") == 0) {
            break;
        }
        struct MenuItem *menuItem = getMenuItemByName(menuItemName);
        if (menuItem != NULL) {
            addMenuItemToTable(&tables[tableNumber - 1], menuItem);
        } else {
            printf("Invalid menu item: %s\n", menuItemName);
        }
    }
}

// Main function
int main() {
    // Print the menu
    printMenu();

    // Get the user's input
    getUserInput();

    // Calculate the total bill for each table
    for (int i = 0; i < getNumTables(); i++) {
        calculateTotalBill(&tables[i]);
    }

    // Print the tables
    printTables();

    return 0;
}