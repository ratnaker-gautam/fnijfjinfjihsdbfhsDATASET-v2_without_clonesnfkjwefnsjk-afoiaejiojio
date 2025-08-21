//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 100
#define NUM_CHOICES 3

char description[MAX_LINE];
char choices[NUM_CHOICES][MAX_LINE];
char userInput[MAX_LINE];
int choice;

void printDescription() {
    printf("%s\n", description);
}

void printChoices() {
    for(int i = 0; i < NUM_CHOICES; i++) {
        printf("%d. %s\n", i+1, choices[i]);
    }
}

void processInput() {
    fgets(userInput, MAX_LINE, stdin);
    userInput[strcspn(userInput, "\n")] = '\0';
    sscanf(userInput, "%d", &choice);
}

void displayChoices() {
    printDescription();
    printChoices();
}

int main() {
    strcpy(description, "You are in a dark medieval castle, the wind howls outside. You hear footsteps approaching...");
    strcpy(choices[0], "Draw your sword and prepare for battle.");
    strcpy(choices[1], "Hide in the shadows and wait for the intruder to pass.");
    strcpy(choices[2], "Search for a hidden passage or secret room.");

    int gameOver = 0;

    while(!gameOver) {
        displayChoices();
        processInput();

        switch(choice) {
            case 1:
                strcpy(description, "You hide successfully and the intruder passes by. You now have the opportunity to sneak past him or attack him from behind.");
                break;
            case 2:
                strcpy(description, "You search the room and find a secret passage leading to a treasure room. You have gained valuable treasure and gold.");
                break;
            case 3:
                strcpy(description, "You engage the intruder in battle, but he proves to be too strong for you. You are defeated and the game is over.");
                gameOver = 1;
                break;
            default:
                strcpy(description, "Invalid choice. Please choose a valid option.");
                break;
        }
    }

    printf("Game Over. You have lost the battle and the treasure is now in the hands of the intruder.\n");

    return 0;
}