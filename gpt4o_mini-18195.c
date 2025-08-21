//GPT-4o-mini DATASET v1.0 Category: Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_GOBLINS 10
#define MAX_CHAIRS 5
#define MAX_BOXES 3

typedef struct {
    char name[20];
    int strength;
} Goblin;

typedef struct {
    int id;
    char description[100];
} Chair;

typedef struct {
    int id;
    char contents[100];
} Box;

void createGoblin(Goblin *goblin, const char *name, int strength) {
    strncpy(goblin->name, name, sizeof(goblin->name) - 1);
    goblin->strength = strength;
}

void displayGoblin(const Goblin *goblin) {
    printf("Goblin Name: %s, Strength: %d\n", goblin->name, goblin->strength);
}

void createChair(Chair *chair, int id, const char *description) {
    chair->id = id;
    strncpy(chair->description, description, sizeof(chair->description) - 1);
}

void createBox(Box *box, int id, const char *contents) {
    box->id = id;
    strncpy(box->contents, contents, sizeof(box->contents) - 1);
}

void displayChair(const Chair *chair) {
    printf("Chair ID: %d, Description: %s\n", chair->id, chair->description);
}

void displayBox(const Box *box) {
    printf("Box ID: %d, Contents: %s\n", box->id, box->contents);
}

void surrealEvent() {
    int event = rand() % 3;
    switch(event) {
        case 0:
            printf("Suddenly, the walls melt like butter under a scorching sun.\n");
            break;
        case 1:
            printf("A flock of purple flamingos dances on the ceiling.\n");
            break;
        case 2:
            printf("Time freezes as the goblins and chairs engage in a philosophical debate.\n");
            break;
    }
}

void startGame() {
    Goblin goblins[MAX_GOBLINS];
    Chair chairs[MAX_CHAIRS];
    Box boxes[MAX_BOXES];

    // Initialize goblins
    createGoblin(&goblins[0], "Wobble", 5);
    createGoblin(&goblins[1], "Flapjack", 7);
    
    // Initialize chairs
    createChair(&chairs[0], 1, "A chair made of spaghetti, perfectly al dente.");
    createChair(&chairs[1], 2, "A transparent chair that holds air with pride.");
    
    // Initialize boxes
    createBox(&boxes[0], 1, "A box of whispers that echo dreams.");
    createBox(&boxes[1], 2, "A box full of forgotten pizza slices; they still sing.");
    
    // Seed random number generator
    srand(time(NULL));

    // Game loop
    while (1) {
        printf("\n--- Surreal Goblin Adventure ---\n");
        
        printf("Goblins:\n");
        for (int i = 0; i < 2; i++) {
            displayGoblin(&goblins[i]);
        }
        
        printf("\nChairs:\n");
        for (int i = 0; i < 2; i++) {
            displayChair(&chairs[i]);
        }
        
        printf("\nBoxes:\n");
        for (int i = 0; i < 2; i++) {
            displayBox(&boxes[i]);
        }
        
        surrealEvent();

        printf("\nPress Enter to continue or type 'exit' to leave the realm of chaos.\n");
        
        char input[10];
        fgets(input, sizeof(input), stdin);
        
        if (strncmp(input, "exit", 4) == 0) {
            printf("Escaping the surreal realm...\n");
            break;
        } else {
            printf("Venturing deeper into the absurd!\n");
        }
    }
}

int main() {
    printf("Welcome to the Surreal Adventure!\n");
    startGame();
    return 0;
}