//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define NAME_LENGTH 20
#define MAX_ACTIONS 3

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int attack;
} Wizard;

typedef struct {
    char name[NAME_LENGTH];
    int health;
    int attack;
} Monster;

typedef struct {
    char description[100];
    Monster monster;
    int treasure;
} Room;

void initializeWizard(Wizard *wizard) {
    strcpy(wizard->name, "Gandalf");
    wizard->health = 100;
    wizard->attack = 20;
}

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].description, "You are in a dark room. A goblin stands before you!");
    strcpy(rooms[0].monster.name, "Goblin");
    rooms[0].monster.health = 30;
    rooms[0].monster.attack = 5;
    rooms[0].treasure = 10;

    strcpy(rooms[1].description, "You enter a cave filled with skeletons!");
    strcpy(rooms[1].monster.name, "Skeleton");
    rooms[1].monster.health = 50;
    rooms[1].monster.attack = 10;
    rooms[1].treasure = 20;

    strcpy(rooms[2].description, "This room is flooded with water. Watch out for the sea monster!");
    strcpy(rooms[2].monster.name, "Sea Monster");
    rooms[2].monster.health = 70;
    rooms[2].monster.attack = 15;
    rooms[2].treasure = 30;

    strcpy(rooms[3].description, "A witch awaits in this eerie chamber!");
    strcpy(rooms[3].monster.name, "Witch");
    rooms[3].monster.health = 80;
    rooms[3].monster.attack = 12;
    rooms[3].treasure = 40;
    
    strcpy(rooms[4].description, "You found a treasure room! But the dragon is guarding it!");
    strcpy(rooms[4].monster.name, "Dragon");
    rooms[4].monster.health = 150;
    rooms[4].monster.attack = 20;
    rooms[4].treasure = 100;
}

void battle(Wizard *wizard, Monster *monster) {
    int choice;
    while (wizard->health > 0 && monster->health > 0) {
        printf("Your Health: %d, %s's Health: %d\n", wizard->health, monster->name, monster->health);
        printf("Choose action:\n1. Attack\n2. Run\n");
        scanf("%d", &choice);

        if (choice == 1) {
            monster->health -= wizard->attack;
            printf("You attacked the %s for %d damage!\n", monster->name, wizard->attack);
            if (monster->health > 0) {
                wizard->health -= monster->attack;
                printf("The %s attacked you for %d damage!\n", monster->name, monster->attack);
            }
        } else if (choice == 2) {
            printf("You ran away!\n");
            break;
        }
        
        if (wizard->health <= 0) {
            printf("You have been defeated by the %s.\n", monster->name);
            break;
        } else if (monster->health <= 0) {
            printf("You defeated the %s!\n", monster->name);
        }
    }
}

void playGame() {
    Wizard wizard;
    Room rooms[MAX_ROOMS];
    int i, totalTreasure = 0;

    initializeWizard(&wizard);
    initializeRooms(rooms);
    
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("\nRoom %d\n", i + 1);
        printf("%s\n", rooms[i].description);
        if (rooms[i].monster.health > 0) {
            battle(&wizard, &rooms[i].monster);
            if (wizard.health <= 0) {
                printf("Game Over! You could not complete the quest.\n");
                return;
            }
            totalTreasure += rooms[i].treasure;
            printf("You collected %d treasure!\n", rooms[i].treasure);
        }
    }

    printf("Congratulations! You completed the quest and collected a total of %d treasures!\n", totalTreasure);
}

int main() {
    srand(time(NULL));
    printf("Welcome to the Wizard's Quest!\n");
    playGame();
    return 0;
}