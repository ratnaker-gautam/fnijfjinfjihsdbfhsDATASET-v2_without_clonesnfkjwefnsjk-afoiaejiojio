//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void startGame();
void forest();
void cave();
void lake();
void displayChoice(char* choices[], int size);
void getInput(char* prompt, char* input, int maxLength);

int main() {
    startGame();
    return 0;
}

void startGame() {
    printf("Welcome to the Mystical Forest Adventure!\n");
    printf("You awaken in a forest surrounded by tall trees.\n");
    printf("Your goal is to find the Lost Treasure of the Ancients.\n\n");
    forest();
}

void forest() {
    printf("You are standing at the edge of a mystical forest.\n");
    printf("There are three paths ahead of you:\n");
    char* choices[] = {"Enter the Cave", "Walk to the Lake", "Venture deeper into the Forest"};
    displayChoice(choices, 3);
    
    char choice[20];
    getInput("Choose your path: ", choice, sizeof(choice));
    
    if (strcmp(choice, "Enter the Cave") == 0) {
        cave();
    } else if (strcmp(choice, "Walk to the Lake") == 0) {
        lake();
    } else if (strcmp(choice, "Venture deeper into the Forest") == 0) {
        printf("You wander deeper into the forest and get lost in the thick undergrowth.\n");
        printf("Game Over! Try again.\n");
        exit(0);
    } else {
        printf("Invalid choice! Please try again.\n");
        forest();
    }
}

void cave() {
    printf("\nYou enter a dark cave. The eerie sounds surround you.\n");
    printf("Inside the cave, you find two paths:\n");
    char* choices[] = {"Go left towards the light", "Go right into the darkness"};
    displayChoice(choices, 2);

    char choice[20];
    getInput("Choose your path: ", choice, sizeof(choice));

    if (strcmp(choice, "Go left towards the light") == 0) {
        printf("You find a hidden treasure chest! You win!\n");
    } else if (strcmp(choice, "Go right into the darkness") == 0) {
        printf("You encounter a sleeping dragon!\n");
        printf("Game Over! Try again.\n");
        exit(0);
    } else {
        printf("Invalid choice! Please try again.\n");
        cave();
    }
}

void lake() {
    printf("\nYou arrive at a beautiful lake with shimmering waters.\n");
    printf("There are two areas you can explore:\n");
    char* choices[] = {"Swim in the lake", "Look for hidden items on the shore"};
    displayChoice(choices, 2);

    char choice[20];
    getInput("Choose your action: ", choice, sizeof(choice));

    if (strcmp(choice, "Swim in the lake") == 0) {
        printf("A giant water creature pulls you down! Game Over!\n");
        exit(0);
    } else if (strcmp(choice, "Look for hidden items on the shore") == 0) {
        printf("You found an ancient artifact! You win!\n");
    } else {
        printf("Invalid choice! Please try again.\n");
        lake();
    }
}

void displayChoice(char* choices[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d. %s\n", i + 1, choices[i]);
    }
}

void getInput(char* prompt, char* input, int maxLength) {
    printf("%s", prompt);
    fgets(input, maxLength, stdin);
    input[strcspn(input, "\n")] = '\0';  // Remove newline character
}