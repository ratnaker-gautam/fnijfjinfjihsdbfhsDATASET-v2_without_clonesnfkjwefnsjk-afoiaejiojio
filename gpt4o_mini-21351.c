//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_PLAYERS 10

typedef struct {
    char name[50];
    float price;
} MenuItem;

typedef struct {
    char playerName[50];
    int itemCount;
    int orderIndices[MAX_ITEMS];
    float totalAmount;
} PlayerOrder;

MenuItem menu[MAX_ITEMS];
PlayerOrder players[MAX_PLAYERS];
int menuSize = 0, playerCount = 0;

void displayMenu() {
    printf("======= Cafe Menu =======\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
    printf("==========================\n");
}

void addMenuItem(char *name, float price) {
    strcpy(menu[menuSize].name, name);
    menu[menuSize].price = price;
    menuSize++;
}

void createPlayerOrder(const char *playerName) {
    strcpy(players[playerCount].playerName, playerName);
    players[playerCount].itemCount = 0;
    players[playerCount].totalAmount = 0;
    playerCount++;
}

void takeOrder(int playerIndex) {
    int itemIndex;
    while (1) {
        printf("Enter menu item number to order (0 to stop): ");
        scanf("%d", &itemIndex);

        if (itemIndex == 0) {
            break;
        } else if (itemIndex < 1 || itemIndex > menuSize) {
            printf("Invalid item number. Please try again.\n");
        } else {
            PlayerOrder *order = &players[playerIndex];
            order->orderIndices[order->itemCount] = itemIndex - 1;
            order->totalAmount += menu[itemIndex - 1].price;
            order->itemCount++;
            printf("Added %s to your order.\n", menu[itemIndex - 1].name);
        }
    }
}

void displayBill(int playerIndex) {
    PlayerOrder *order = &players[playerIndex];
    printf("\n======= Bill for %s =======\n", order->playerName);
    for (int i = 0; i < order->itemCount; i++) {
        int menuIndex = order->orderIndices[i];
        printf("%s - $%.2f\n", menu[menuIndex].name, menu[menuIndex].price);
    }
    printf("Total Amount: $%.2f\n", order->totalAmount);
    printf("============================\n\n");
}

int main() {
    addMenuItem("Coffee", 2.50);
    addMenuItem("Tea", 1.50);
    addMenuItem("Sandwich", 5.00);
    addMenuItem("Cake", 3.00);
    addMenuItem("Juice", 2.00);
    
    char playerName[50];
    printf("Welcome to the Cafe Billing System!\n\n");

    while (playerCount < MAX_PLAYERS) {
        printf("Enter your name (or type 'exit' to finish): ");
        scanf("%s", playerName);
        if (strcmp(playerName, "exit") == 0) {
            break;
        }
        createPlayerOrder(playerName);
        
        displayMenu();
        int currentPlayerIndex = playerCount - 1; // latest player added
        takeOrder(currentPlayerIndex);
        
        displayBill(currentPlayerIndex);
    }

    printf("Thank you for using the Cafe Billing System! Goodbye.\n");
    return 0;
}