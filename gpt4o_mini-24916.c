//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 30
#define MAX_NPCS 5
#define MAX_ITEMS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
} Character;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
} NPC;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int healing;
} Item;

void display_intro() {
    printf("Welcome to the Tranquil Realm!\n");
    printf("In this peaceful land, your journey awaits.\n");
    printf("Will you brave the adventure ahead? (yes/no)\n");
}

void create_character(Character *player) {
    printf("Enter your character's name: ");
    fgets(player->name, MAX_NAME_LENGTH, stdin);
    player->name[strcspn(player->name, "\n")] = 0;  // Remove newline
    player->health = 100;
    player->attack = 10;
    printf("Welcome, %s! Your journey begins...\n", player->name);
}

void generate_npcs(NPC npcs[MAX_NPCS]) {
    const char *npc_names[MAX_NPCS] = {"Aldor", "Elysia", "Fenris", "Mira", "Thalion"};
    
    for (int i = 0; i < MAX_NPCS; i++) {
        strncpy(npcs[i].name, npc_names[i], MAX_NAME_LENGTH);
        npcs[i].health = rand() % 50 + 50;  // Health between 50 and 100
        npcs[i].attack = rand() % 10 + 5;    // Attack between 5 and 15
    }
}

void display_npcs(NPC npcs[MAX_NPCS]) {
    printf("You encounter the following characters:\n");
    for (int i = 0; i < MAX_NPCS; i++) {
        printf("%d. %s (Health: %d, Attack: %d)\n", i + 1, npcs[i].name, npcs[i].health, npcs[i].attack);
    }
}

void create_items(Item items[MAX_ITEMS]) {
    const char *item_names[MAX_ITEMS] = {"Healing Potion", "Mana Elixir", "Strength Brew", "Agility Drink", "Fortitude Potion"};
    
    for (int i = 0; i < MAX_ITEMS; i++) {
        strncpy(items[i].name, item_names[i], MAX_NAME_LENGTH);
        items[i].healing = (i + 1) * 20;  // Healing increases with item index
    }
}

void display_items(Item items[MAX_ITEMS]) {
    printf("You find the following items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d. %s (Healing: %d)\n", i + 1, items[i].name, items[i].healing);
    }
}

void heal_player(Character *player, Item *item) {
    player->health += item->healing;
    printf("%s healed for %d health using %s.\n", player->name, item->healing, item->name);
}

void encounter_npc(Character *player, NPC *npc) {
    printf("You have encountered %s!\n", npc->name);
    printf("Health: %d, Attack: %d\n", npc->health, npc->attack);
    
    while (player->health > 0 && npc->health > 0) {
        printf("You attack %s!\n", npc->name);
        npc->health -= player->attack;
        printf("%s's health is now %d.\n", npc->name, npc->health);
        
        if (npc->health > 0) {
            printf("%s attacks you!\n", npc->name);
            player->health -= npc->attack;
            printf("Your health is now %d.\n", player->health);
        }
        
        if (player->health <= 0) {
            printf("You have been defeated. Game Over.\n");
            exit(0);
        } else if (npc->health <= 0) {
            printf("You have defeated %s! Well done!\n", npc->name);
        }
    }
}

int main() {
    srand(time(NULL));
    
    Character player;
    NPC npcs[MAX_NPCS];
    Item items[MAX_ITEMS];
    
    display_intro();
    char choice[5];
    fgets(choice, sizeof(choice), stdin);
    
    if (strcmp(choice, "yes\n") == 0) {
        create_character(&player);
        generate_npcs(npcs);
        create_items(items);
        
        display_npcs(npcs);
        
        while(1) {
            printf("Do you want to (1) Encounter an NPC or (2) Check items? (Enter any other key to quit): ");
            fgets(choice, sizeof(choice), stdin);
            int option = atoi(choice);
            
            if (option == 1) {
                int npc_choice;
                printf("Choose an NPC by number (1-%d): ", MAX_NPCS);
                fgets(choice, sizeof(choice), stdin);
                npc_choice = atoi(choice) - 1;
                
                if (npc_choice >= 0 && npc_choice < MAX_NPCS) {
                    encounter_npc(&player, &npcs[npc_choice]);
                } else {
                    printf("Invalid choice. Please try again.\n");
                }
            } else if (option == 2) {
                display_items(items);
                printf("Which item would you like to use? (1-%d): ", MAX_ITEMS);
                fgets(choice, sizeof(choice), stdin);
                int item_choice = atoi(choice) - 1;
                
                if (item_choice >= 0 && item_choice < MAX_ITEMS) {
                    heal_player(&player, &items[item_choice]);
                } else {
                    printf("Invalid choice. Please try again.\n");
                }
            } else {
                printf("Thank you for playing! Your journey ends here.\n");
                break;
            }
        }
    } else {
        printf("Feel free to come back when you are ready for an adventure.\n");
    }

    return 0;
}