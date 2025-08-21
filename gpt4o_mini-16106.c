//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT 100
#define MAX_SCENES 10

typedef struct {
    char description[MAX_INPUT];
    char optionA[MAX_INPUT];
    char optionB[MAX_INPUT];
    int nextSceneA;
    int nextSceneB;
} Scene;

void clearInputBuffer() {
    while (getchar() != '\n');
}

void printScene(Scene *scene, int sceneNumber) {
    printf("\nScene %d:\n", sceneNumber);
    printf("%s\n", scene->description);
    printf("A: %s\n", scene->optionA);
    printf("B: %s\n", scene->optionB);
}

char *getUserInput() {
    static char input[MAX_INPUT];
    fgets(input, MAX_INPUT, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character
    return input;
}

int main() {
    Scene scenes[MAX_SCENES] = {
        {"You find yourself in a dark forest.", "Explore deeper into the forest.", "Return to the safety of home.", 1, 2},
        {"You stumble upon an ancient ruin.", "Inspect the ruins.", "Leave them be.", 3, 4},
        {"You safely arrived home.", "Rest and recover.", "Go back to the forest.", 5, 0},
        {"Inside the ruins, you find a treasure chest.", "Open the chest.", "Leave the chest alone.", 6, 2},
        {"You found nothing of interest in the ruins.", "Try again.", "Head home.", 1, 3},
        {"You have rested and recovered.", "Go on another adventure.", "Stay home forever.", 0, 2},
        {"The chest contains gold!", "Take the gold.", "Close the chest and leave.", 7, 2},
        {"The chest is cursed!", "Fight the curse.", "Flee in terror!", 2, 2}
    };

    int currentScene = 0;
    
    printf("Welcome to the Text Adventure Game!\n");
    printf("Type A or B to choose your path. Type 'quit' to exit.\n");

    while (1) {
        printScene(&scenes[currentScene], currentScene);
        char *input = getUserInput();

        if (strcmp(input, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        }

        if (strcmp(input, "A") == 0 || strcmp(input, "a") == 0) {
            if (scenes[currentScene].nextSceneA >= 0) {
                currentScene = scenes[currentScene].nextSceneA;
            } else {
                printf("Invalid choice! Try again.\n");
            }
        } else if (strcmp(input, "B") == 0 || strcmp(input, "b") == 0) {
            if (scenes[currentScene].nextSceneB >= 0) {
                currentScene = scenes[currentScene].nextSceneB;
            } else {
                printf("Invalid choice! Try again.\n");
            }
        } else {
            printf("Invalid input! Please type A or B, or 'quit' to exit.\n");
        }
    }

    return 0;
}