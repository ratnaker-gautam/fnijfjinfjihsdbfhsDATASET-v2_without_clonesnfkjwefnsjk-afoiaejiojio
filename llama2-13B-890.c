//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_TREASURE_AMOUNT 1000

// Global variables
int current_room = 0;
int treasure_amount = 0;
char name[MAX_NAME_LENGTH];

// Function declarations
void display_room_descrition(int room_number);
void take_action(char *action);
void update_treasure_amount(int amount);

int main() {
    // Welcome message
    printf("Welcome to the Mystical Forest Adventure Game!\n");

    // Get player's name
    printf("What is your name? ");
    fgets(name, MAX_NAME_LENGTH, stdin);

    // Start the adventure
    display_room_descrition(current_room);

    // Game loop
    while (1) {
        // Display current room description
        display_room_descrition(current_room);

        // Get player's action
        printf("What would you like to do? ");
        fgets(name, MAX_NAME_LENGTH, stdin);

        // Take action
        take_action(name);

        // Update treasure amount
        update_treasure_amount(treasure_amount);

        // Check for win or loss
        if (treasure_amount == MAX_TREASURE_AMOUNT) {
            printf("Congratulations! You found the hidden treasure! \n");
            break;
        } else if (treasure_amount == 0) {
            printf("Sorry, you ran out of lives. Game over! \n");
            break;
        }
    }

    return 0;
}

// Functions
void display_room_descrition(int room_number) {
    switch (room_number) {
        case 1:
            printf("You find yourself in a dense forest. The trees tower above you, casting dappled shadows on the forest floor. A narrow path winds through the trees, beckoning you to follow it. \n");
            break;
        case 2:
            printf("As you walk along the path, you come across a clearing. In the center of the clearing stands a massive stone statue of a long-forgotten king. The statue is covered in moss and lichen, and its eyes seem to stare out into the distance. \n");
            break;
        case 3:
            printf("You enter a dark cave. The air is damp and musty, and the only light comes from a faint glow emanating from the walls. You can hear the distant sound of dripping water echoing off the walls. \n");
            break;
        default:
            printf("Invalid room number. Please try again. \n");
            break;
    }
}

void take_action(char *action) {
    if (strcmp(action, "follow path") == 0) {
        current_room++;
    } else if (strcmp(action, "examine statue") == 0) {
        treasure_amount += 100;
    } else if (strcmp(action, "enter cave") == 0) {
        current_room = 3;
    } else {
        printf("Invalid action. Please try again. \n");
    }
}

void update_treasure_amount(int amount) {
    treasure_amount += amount;
}