//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: enthusiastic
// Embark on a grand adventure to conquer the realms of inventory management!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Behold, the majestic structure that holds our precious inventory items!
typedef struct Item {
    int id;                // A unique identifier for each item
    char *name;            // The name of the item, a beacon of clarity
    float price;           // The worth of the item, a treasure to behold
    int quantity;          // The number of items in stock, a treasure trove to count
} Item;

// A grand tapestry to store our glorious collection of items
Item *inventory = NULL;

// The number of items currently gracing our inventory, a testament to our abundance
int inventorySize = 0;

// Welcome to our humble abode, a haven for inventory management
int main() {
    // Let us begin by establishing the initial state of our inventory
    initInventory();

    // Now, let us embark on a series of enchanting quests to manage our inventory with grace and precision

    // Quest #1: Adding a new item to our treasure trove
    printf("A new treasure has arrived! Enter its name, price, and quantity:\n");
    char itemName[100];
    float itemPrice;
    int itemQuantity;
    scanf("%s %f %d", itemName, &itemPrice, &itemQuantity);
    addItem(itemName, itemPrice, itemQuantity);

    // Quest #2: Removing an item from our overflowing coffers
    printf("Alas, we must bid farewell to an item. Enter its ID:\n");
    int itemId;
    scanf("%d", &itemId);
    removeItem(itemId);

    // Quest #3: Updating the quantity of an item in our ever-changing inventory
    printf("The quantity of an item hath changed! Enter its ID and new quantity:\n");
    int updateItemId;
    int updateQuantity;
    scanf("%d %d", &updateItemId, &updateQuantity);
    updateItemQuantity(updateItemId, updateQuantity);

    // Quest #4: Displaying the entirety of our glorious inventory, a sight to behold
    printf("Behold, the treasures we possess! Our majestic inventory:\n");
    printInventory();

    // Having completed our quests, we bid thee farewell, adventurer, and thank thee for thy patronage
    return 0;
}

// Initialize our inventory, a foundation for our grand endeavors
void initInventory() {
    printf("Initializing our inventory, a sanctuary for treasures untold!\n");
    inventorySize = 0;
    inventory = (Item *)malloc(sizeof(Item) * 10); // A humble abode for our initial items
}

// Add a new item to our ever-growing collection of treasures
void addItem(char *name, float price, int quantity) {
    printf("A new jewel adorns our inventory! Adding:\n");
    printf("Name: %s\n", name);
    printf("Price: %.2f\n", price);
    printf("Quantity: %d\n", quantity);

    // Reallocate our inventory if it becomes too cramped
    if (inventorySize == 10) {
        inventory = (Item *)realloc(inventory, sizeof(Item) * (inventorySize + 10));
    }

    // Welcome the new item into our fold
    inventory[inventorySize].id = inventorySize;
    inventory[inventorySize].name = strdup(name);
    inventory[inventorySize].price = price;
    inventory[inventorySize].quantity = quantity;

    // Behold, our inventory grows in splendor!
    inventorySize++;
}

// Remove an item from our inventory, bidding it a fond farewell
void removeItem(int id) {
    printf("Alas, we must part ways with an item. Removing ID: %d\n", id);

    // Locate the item destined for departure
    int itemIndex = -1;
    for (int i = 0; i < inventorySize; i++) {
        if (inventory[i].id == id) {
            itemIndex = i;
            break;
        }
    }

    // Farewell, dear item, your presence shall be missed
    if (itemIndex != -1) {
        free(inventory[itemIndex].name);

        // Shift the remaining items to fill the void left by the departed item
        for (int i = itemIndex; i < inventorySize - 1; i++) {
            inventory[i] = inventory[i + 1];
        }

        // Shrink our inventory, allowing for new treasures to fill the void
        inventorySize--;
    } else {
        printf("Item not found. Inventory remains undisturbed.\n");
    }
}

// Update the quantity of an item, adjusting its presence within our inventory
void updateItemQuantity(int id, int quantity) {
    printf("Altering the quantity of an item. ID: %d, New Quantity: %d\n", id, quantity);

    // Locate the item in our inventory, a matter of great importance
    int itemIndex = -1;
    for (int i = 0; i < inventorySize; i++) {
        if (inventory[i].id == id) {
            itemIndex = i;
            break;
        }
    }

    // If the item exists, we proceed with the quantity adjustment
    if (itemIndex != -1) {
        inventory[itemIndex].quantity = quantity;
        printf("Quantity updated. Inventory reflects the change.\n");
    } else {
        printf("Item not found. Inventory remains unchanged.\n");
    }
}

// Display our inventory in all its glory, a testament to our meticulous management
void printInventory() {
    printf("Behold, our inventory, a treasure trove of riches:\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("| ID | Name | Price | Quantity |\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < inventorySize; i++) {
        printf("| %2d | %s | %.2f | %d |\n", inventory[i].id, inventory[i].name, inventory[i].price, inventory[i].quantity);
    }
    printf("--------------------------------------------------------------------------------\n");
}