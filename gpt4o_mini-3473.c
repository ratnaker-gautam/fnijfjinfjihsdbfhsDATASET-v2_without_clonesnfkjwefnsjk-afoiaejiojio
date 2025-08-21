//GPT-4o-mini DATASET v1.0 Category: Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 20

// Item structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int power;
} Item;

// Player structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int score;
    Item inventory[MAX_ITEMS];
    int itemCount;
} Player;

// Function to initialize a player
void initPlayer(Player *p, const char *name) {
    strncpy(p->name, name, MAX_NAME_LENGTH);
    p->health = 100;
    p->score = 0;
    p->itemCount = 0;
}

// Function to add an item to a player's inventory
void addItem(Player *p, const char *itemName, int power) {
    if(p->itemCount < MAX_ITEMS) {
        strncpy(p->inventory[p->itemCount].name, itemName, MAX_NAME_LENGTH);
        p->inventory[p->itemCount].power = power;
        p->itemCount++;
    } else {
        printf("Inventory full! Cannot add %s.\n", itemName);
    }
}

// Function to display player information
void displayPlayerInfo(const Player *p) {
    printf("Player: %s\n", p->name);
    printf("Health: %d\n", p->health);
    printf("Score: %d\n", p->score);
    printf("Inventory:\n");
    for(int i = 0; i < p->itemCount; i++) {
        printf("  Item %d: %s (Power: %d)\n", i + 1, p->inventory[i].name, p->inventory[i].power);
    }
}

// Function to simulate a futuristic battle
void futuristicBattle(Player *attacker, Player *defender) {
    int damage = rand() % 20 + 1; // Random damage between 1 and 20
    defender->health -= damage;
    printf("%s attacks %s for %d damage!\n", attacker->name, defender->name, damage);
    
    if(defender->health <= 0) {
        printf("%s has been defeated!\n", defender->name);
        attacker->score += 10;
        printf("%s gains 10 points! Score: %d\n", attacker->name, attacker->score);
    } else {
        printf("%s has %d health remaining.\n", defender->name, defender->health);
    }
}

// Function to select an item for battle
void selectItem(Player *p) {
    if(p->itemCount == 0) {
        printf("No items in inventory.\n");
        return;
    }
    
    printf("Select an item for battle (1 to %d):\n", p->itemCount);
    for(int i = 0; i < p->itemCount; i++) {
        printf("  %d: %s (Power: %d)\n", i + 1, p->inventory[i].name, p->inventory[i].power);
    }
    
    int choice;
    scanf("%d", &choice);
    if(choice < 1 || choice > p->itemCount) {
        printf("Invalid selection.\n");
        return;
    }
    
    // Apply item effect (for simplicity, just displaying that item is used)
    printf("%s uses %s in battle!\n", p->name, p->inventory[choice - 1].name);
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    
    Player players[MAX_PLAYERS];
    int playerCount = 0;
    
    // Initialize players
    initPlayer(&players[playerCount++], "Zara");
    initPlayer(&players[playerCount++], "Orion");
    
    // Add items to players
    addItem(&players[0], "Laser Sword", 15);
    addItem(&players[0], "Energy Shield", 5);
    addItem(&players[1], "Plasma Gun", 20);
    addItem(&players[1], "Nano Medpack", 10);
    
    // Main game loop
    char command[20];
    printf("Welcome to the Galactic Arena! Type 'fight' to battle or 'info' to view player stats.\n");
    
    while(1) {
        printf("\nEnter command: ");
        scanf("%s", command);
        
        if(strcmp(command, "info") == 0) {
            for(int i = 0; i < playerCount; i++) {
                displayPlayerInfo(&players[i]);
            }
        } else if(strcmp(command, "fight") == 0) {
            selectItem(&players[0]); // Zara selects an item for battle
            futuristicBattle(&players[0], &players[1]); // Zara fights Orion
            if(players[1].health <= 0) break; // End game if defeat
        } else {
            printf("Unknown command. Please try 'fight' or 'info'.\n");
        }
    }
    
    printf("Game Over! Final Scores:\n");
    for(int i = 0; i < playerCount; i++) {
        printf("%s: %d points\n", players[i].name, players[i].score);
    }
    
    return 0;
}