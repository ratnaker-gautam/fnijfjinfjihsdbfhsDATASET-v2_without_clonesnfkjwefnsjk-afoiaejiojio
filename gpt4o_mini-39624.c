//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: thoughtful
#include <stdio.h>
#include <string.h>

#define MAX_INPUT 50

// Define game states
typedef enum {
    START,
    TAVERN,
    FOREST,
    CAVE,
    TREASURE,
    END
} GameState;

// Function prototypes
void printIntro();
GameState handleInput(char *input, GameState state);
void tavernScene();
void forestScene();
void caveScene();
void treasureScene();

int main() {
    char input[MAX_INPUT];
    GameState state = START;

    printIntro();

    while (state != END) {
        printf("What would you like to do? ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        state = handleInput(input, state);
    }

    printf("Thank you for playing!\n");
    return 0;
}

void printIntro() {
    printf("Welcome to the Land of Mystoria!\n");
    printf("You are an adventurer seeking treasures and facing challenges.\n");
    printf("Your journey begins at the local tavern.\n");
}

GameState handleInput(char *input, GameState state) {
    switch (state) {
        case START:
            if (strcasecmp(input, "go to tavern") == 0) {
                tavernScene();
                return TAVERN;
            } else {
                printf("Invalid option. You can only 'go to tavern'.\n");
            }
            break;

        case TAVERN:
            if (strcasecmp(input, "talk to bartender") == 0) {
                printf("The bartender gives you a quest to find a hidden treasure in the forest.\n");
            }
            else if (strcasecmp(input, "leave tavern") == 0) {
                printf("You leave the tavern and head towards the forest.\n");
                return FOREST;
            } else {
                printf("Invalid option. You can either 'talk to bartender' or 'leave tavern'.\n");
            }
            break;

        case FOREST:
            if (strcasecmp(input, "explore forest") == 0) {
                printf("You wander deep into the forest and find a hidden cave.\n");
                return CAVE;
            } else {
                printf("Invalid option. You can only 'explore forest'.\n");
            }
            break;

        case CAVE:
            if (strcasecmp(input, "enter cave") == 0) {
                printf("Inside the cave, you discover a trove of treasures guarded by a dragon.\n");
                return TREASURE;
            } else {
                printf("Invalid option. You can only 'enter cave'.\n");
            }
            break;

        case TREASURE:
            if (strcasecmp(input, "fight dragon") == 0) {
                printf("You bravely battle the dragon and emerge victorious!\n");
                printf("You've obtained the treasures and become a legend.\n");
                return END;
            } else {
                printf("Invalid option. You can only 'fight dragon'.\n");
            }
            break;

        default:
            break;
    }
    return state;
}

void tavernScene() {
    printf("Inside the tavern, you see a warm fireplace and hear laughter.\n");
    printf("A mysterious bartender looks at you, inviting you to approach.\n");
}

void forestScene() {
    printf("The forest is lush and vibrant, filled with the sounds of nature.\n");
    printf("You feel a sense of adventure as you traverse through the trees.\n");
}

void caveScene() {
    printf("The cave is dark and damp, with echoes of water dripping.\n");
    printf("You sense that danger lies ahead...\n");
}

void treasureScene() {
    printf("The treasure room is filled with gold and jewels gleaming in the dark.\n");
    printf("A dragon growls, and it's time to make your choice...\n");
}