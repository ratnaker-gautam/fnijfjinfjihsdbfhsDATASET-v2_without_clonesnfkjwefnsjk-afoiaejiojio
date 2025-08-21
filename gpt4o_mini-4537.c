//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 5
#define MAX_MONSTERS 3
#define NUM_ITEMS 3

const char *rooms[NUM_ROOMS] = {
    "a dark hallway",
    "an eerie library",
    "a creepy attic",
    "a haunted basement",
    "a spooky living room"
};

const char *monsters[MAX_MONSTERS] = {
    "a ghost",
    "a zombie",
    "a vampire"
};

const char *items[NUM_ITEMS] = {
    "a flashlight",
    "a magical amulet",
    "a potion of bravery"
};

typedef struct {
    int health;
    int has_flashlight;
    int has_amulet;
    int has_potion;
} Player;

void displayRoom(int roomIndex) {
    printf("You enter %s.\n", rooms[roomIndex]);
}

void encounterMonster(Player *player) {
    int monsterIndex = rand() % MAX_MONSTERS;
    printf("Oh no! You encountered %s!\n", monsters[monsterIndex]);
    
    if (player->has_amulet) {
        printf("You use your magical amulet to scare the %s away!\n", monsters[monsterIndex]);
        return;
    }

    if (player->health > 0) {
        player->health -= 10;
        printf("You fight bravely but lose some health. Your health is now %d.\n", player->health);
    } else {
        printf("You were defeated by the %s... Game Over.\n", monsters[monsterIndex]);
        exit(0);
    }
}

void findItem(Player *player) {
    int itemIndex = rand() % NUM_ITEMS;
    switch (itemIndex) {
        case 0:
            player->has_flashlight = 1;
            printf("You found %s! Now you can see in the dark.\n", items[itemIndex]);
            break;
        case 1:
            player->has_amulet = 1;
            printf("You found %s! It will protect you from monsters.\n", items[itemIndex]);
            break;
        case 2:
            player->has_potion = 1;
            printf("You found %s! It will restore your health.\n", items[itemIndex]);
            player->health += 10;
            printf("Your health is restored to %d.\n", player->health);
            break;
    }
}

void showStatus(Player *player) {
    printf("Player Status: Health: %d, Flashlight: %s, Amulet: %s, Potion: %s\n",
           player->health,
           player->has_flashlight ? "Yes" : "No",
           player->has_amulet ? "Yes" : "No",
           player->has_potion ? "Yes" : "No");
}

int main() {
    srand(time(NULL));
    Player player = {100, 0, 0, 0};

    printf("Welcome to the Haunted House Simulator!\n");
    showStatus(&player);
    
    for (int i = 0; i < NUM_ROOMS; i++) {
        displayRoom(i);
        
        int action = rand() % 3;
        if (action == 0) {
            encounterMonster(&player);
        } else if (action == 1) {
            findItem(&player);
        }
        
        showStatus(&player);
        
        if (player.health <= 0) {
            printf("You have died. Better luck next time!\n");
            break;
        }

        printf("You leave %s.\n\n", rooms[i]);
    }

    printf("You bravely explored the haunted house and made it back out alive!\n");
    return 0;
}