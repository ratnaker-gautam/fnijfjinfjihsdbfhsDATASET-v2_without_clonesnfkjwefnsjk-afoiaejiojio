//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_PLAYERS 4

typedef struct {
    char name[30];
    float price;
} MenuItem;

typedef struct {
    char playerName[30];
    float totalBill;
} Player;

MenuItem menu[MAX_ITEMS];
Player players[MAX_PLAYERS];

int menuCount = 0;
int playerCount = 0;

void initMenu() {
    strcpy(menu[0].name, "Coffee");
    menu[0].price = 2.50;

    strcpy(menu[1].name, "Tea");
    menu[1].price = 1.50;

    strcpy(menu[2].name, "Sandwich");
    menu[2].price = 5.00;

    strcpy(menu[3].name, "Cake");
    menu[3].price = 3.00;

    strcpy(menu[4].name, "Juice");
    menu[4].price = 2.00;

    menuCount = 5;
}

void addPlayer(const char *name) {
    if (playerCount < MAX_PLAYERS) {
        strcpy(players[playerCount].playerName, name);
        players[playerCount].totalBill = 0.0;
        playerCount++;
    } else {
        printf("Maximum number of players reached!\n");
    }
}

void displayMenu() {
    printf("\n--- Cafe Menu ---\n");
    for (int i = 0; i < menuCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, menu[i].name, menu[i].price);
    }
}

void orderItem(int playerIndex) {
    int itemIndex, quantity;
    displayMenu();
    printf("Enter item number to order (0 to finish ordering): ");
    scanf("%d", &itemIndex);

    while(itemIndex != 0) {
        if (itemIndex > 0 && itemIndex <= menuCount) {
            printf("Enter quantity for %s: ", menu[itemIndex - 1].name);
            scanf("%d", &quantity);
            float cost = quantity * menu[itemIndex - 1].price;
            players[playerIndex].totalBill += cost;
            printf("%d x %s = $%.2f added to your bill.\n", quantity, menu[itemIndex - 1].name, cost);
        } else {
            printf("Invalid item number. Please try again.\n");
        }
        printf("Enter item number to order (0 to finish ordering): ");
        scanf("%d", &itemIndex);
    }
}

void resetBills() {
    for (int i = 0; i < playerCount; i++) {
        players[i].totalBill = 0.0;
    }
}

void displayBills() {
    printf("\n--- Player Bills ---\n");
    for (int i = 0; i < playerCount; i++) {
        printf("%s's Total Bill: $%.2f\n", players[i].playerName, players[i].totalBill);
    }
}

int main() {
    int choice;
    char playerName[30];

    initMenu();
    printf("Welcome to the Cafe Billing System!\n");

    while(1) {
        printf("\n1. Add Player\n2. Order Item\n3. Display Bills\n4. Reset Bills\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter player name: ");
                scanf("%s", playerName);
                addPlayer(playerName);
                break;

            case 2:
                printf("Select a player (0 to cancel):\n");
                for (int i = 0; i < playerCount; i++) {
                    printf("%d. %s\n", i + 1, players[i].playerName);
                }
                printf("Choose player number: ");
                int playerNum;
                scanf("%d", &playerNum);
                if (playerNum > 0 && playerNum <= playerCount) {
                    orderItem(playerNum - 1);
                } else {
                    printf("Cancelled.\n");
                }
                break;

            case 3:
                displayBills();
                break;

            case 4:
                resetBills();
                printf("Bills reset!\n");
                break;

            case 5:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice! Please choose again.\n");
                break;
        }
    }

    return 0;
}