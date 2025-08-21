//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: puzzling
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_SCENES 5

typedef struct {
    char description[MAX_LENGTH];
    char optionA[MAX_LENGTH];
    char optionB[MAX_LENGTH];
    int nextA;
    int nextB;
} Scene;

void printScene(Scene scene) {
    printf("%s\n", scene.description);
    printf("A: %s\n", scene.optionA);
    printf("B: %s\n", scene.optionB);
}

int getChoice() {
    char choice;
    while (1) {
        printf("Enter your choice (A/B): ");
        scanf(" %c", &choice);
        if (choice == 'A' || choice == 'B') {
            return choice == 'A' ? 0 : 1; // Return 0 for choice A, 1 for choice B
        } else {
            printf("Invalid choice. Please choose A or B.\n");
        }
    }
}

void initializeScenes(Scene scenes[]) {
    strcpy(scenes[0].description, "You find yourself in a dimly lit hallway of an ancient castle.");
    strcpy(scenes[0].optionA, "Go to the library.");
    strcpy(scenes[0].optionB, "Enter the spooky room.");

    strcpy(scenes[1].description, "You enter the library filled with dusty books.");
    strcpy(scenes[1].optionA, "Explore the shelves.");
    strcpy(scenes[1].optionB, "Return to the hallway.");

    strcpy(scenes[2].description, "In the spooky room, you find a locked chest.");
    strcpy(scenes[2].optionA, "Try to open the chest.");
    strcpy(scenes[2].optionB, "Leave the spooky room.");

    strcpy(scenes[3].description, "You find a mysterious key on the shelf in the library.");
    strcpy(scenes[3].optionA, "Take the key.");
    strcpy(scenes[3].optionB, "Leave it and go back.");

    strcpy(scenes[4].description, "You opened the chest to find a treasure map!");
    strcpy(scenes[4].optionA, "Follow the map.");
    strcpy(scenes[4].optionB, "Store it for later.");
}

int main() {
    Scene scenes[MAX_SCENES];
    initializeScenes(scenes);

    int currentScene = 0;
    int treasureFound = 0;

    printf("Welcome to the Mysterious Castle Adventure!\n");

    while (currentScene < MAX_SCENES) {
        printScene(scenes[currentScene]);
        
        int choice = getChoice();
        
        if (currentScene == 0) {
            currentScene = choice == 0 ? 1 : 2; // 0 = library, 1 = spooky room
        } else if (currentScene == 1) {
            currentScene = choice == 0 ? 3 : 0; // 0 = explore shelves, 1 = hallway
        } else if (currentScene == 2) {
            if (treasureFound) {
                printf("You already found the treasure! You can leave or search again.\n");
                currentScene = choice == 0 ? 0 : 2; // 0 = leave chest, 1 = leave room
            } else {
                currentScene = choice == 0 ? 4 : 0; // 0 = open chest, 1 = leave room
                if (currentScene == 4) {
                    treasureFound = 1;
                }
            }
        } else if (currentScene == 3) {
            if (choice == 0) {
                printf("You took the key and feel it's going to be useful.\n");
            }
            currentScene = 0; // Go back to hallway after making a choice
        } else if (currentScene == 4) {
            if (choice == 0) {
                printf("You follow the map to a secret exit, you've escaped!\n");
                break; // End game if you found the exit
            } else {
                printf("You decided to keep the treasure map, good luck.\n");
                currentScene = 0; // Go back to the hallway
            }
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}