//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int hologramID;
    int credits;
} User;

typedef struct {
    char itemName[MAX_NAME_LENGTH];
    int price;
} MarketplaceItem;

User users[MAX_USERS];
MarketplaceItem items[MAX_ITEMS];
int userCount = 0, itemCount = 0;

void initializeMarketplace() {
    strcpy(items[0].itemName, "Holo-Sword");
    items[0].price = 150;

    strcpy(items[1].itemName, "Quantum Shield");
    items[1].price = 250;

    strcpy(items[2].itemName, "Advanced Healing Potion");
    items[2].price = 75;

    itemCount = 3;
}

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached.\n");
        return;
    }

    User newUser;
    printf("Enter your name (Max %d characters): ", MAX_NAME_LENGTH - 1);
    scanf("%s", newUser.name);
    newUser.hologramID = userCount + 1; // Simple incremental ID for users
    newUser.credits = 500; // Starting credits

    users[userCount] = newUser;
    userCount++;

    printf("Registration successful! Your Hologram ID: %d\n", newUser.hologramID);
}

void displayMarketplace() {
    printf("\n--- Marketplace ---\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %s - Price: %d credits\n", i + 1, items[i].itemName, items[i].price);
    }
}

void buyItem(int userIndex) {
    int itemIndex;
    printf("Choose an item to purchase (1 to %d): ", itemCount);
    scanf("%d", &itemIndex);
    itemIndex--; // Correcting for array index

    if (itemIndex < 0 || itemIndex >= itemCount) {
        printf("Invalid item selection.\n");
        return;
    }
    
    if (users[userIndex].credits >= items[itemIndex].price) {
        users[userIndex].credits -= items[itemIndex].price;
        printf("You have successfully purchased %s!\n", items[itemIndex].itemName);
        printf("Remaining credits: %d\n", users[userIndex].credits);
    } else {
        printf("Insufficient credits to purchase %s. You need %d more credits.\n",
                items[itemIndex].itemName, items[itemIndex].price - users[userIndex].credits);
    }
}

void userMenu(int userIndex) {
    char choice;
    do {
        printf("\n--- User Menu ---\n");
        printf("Welcome %s (Hologram ID: %d), your credits: %d\n", 
                users[userIndex].name, users[userIndex].hologramID, users[userIndex].credits);
        printf("1. View Marketplace\n");
        printf("2. Buy Item\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                displayMarketplace();
                break;
            case '2':
                buyItem(userIndex);
                break;
            case '3':
                printf("Exiting User Menu.\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != '3');
}

int main() {
    int choice;

    initializeMarketplace();

    do {
        printf("\n--- Welcome to HoloVerse ---\n");
        printf("1. Register User\n");
        printf("2. Enter User Menu\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if (userCount == 0) {
                    printf("No users registered.\n");
                } else {
                    int hologramID;
                    printf("Enter your Hologram ID: ");
                    scanf("%d", &hologramID);
                    if (hologramID > 0 && hologramID <= userCount) {
                        userMenu(hologramID - 1); // Convert to 0-index
                    } else {
                        printf("Invalid Hologram ID.\n");
                    }
                }
                break;
            case 3:
                printf("Thank you for visiting HoloVerse!\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (choice != 3);

    return 0;
}