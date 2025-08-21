//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define ROMANTIC_DIALOGUE 1
#define ADVENTURE_DIALOGUE 2

#define MAX_NAME_LENGTH 20
#define MAX_ROMANTIC_MESSAGES 10

struct romantic_message {
    char *message;
    int type;
};

struct adventure_message {
    char *message;
    int type;
};

int main() {
    srand(time(NULL));

    // Initialize game variables
    int current_scene = ROMANTIC_DIALOGUE;
    int current_message_index = 0;
    char player_name[MAX_NAME_LENGTH];
    char romantic_messages[MAX_ROMANTIC_MESSAGES][50];
    char adventure_messages[MAX_ROMANTIC_MESSAGES][50];

    // Welcome the player
    printf("Welcome to Romantic Adventure! \n");

    // Ask the player for their name
    printf("What's your name, my dear? ");
    fgets(player_name, MAX_NAME_LENGTH, stdin);

    // Start the adventure
    current_scene = ADVENTURE_DIALOGUE;

    // Loop through the game
    while (1) {
        // Check if the player wants to continue
        if (current_scene == ADVENTURE_DIALOGUE) {
            printf("You find yourself in a dense forest, surrounded by towering trees and the sweet scent of wildflowers. \n");
            printf("Do you want to continue on your adventure? (Y/N) ");
            char choice = getchar();
            if (choice == 'N') {
                break;
            }
        }

        // Display the next message
        if (current_scene == ROMANTIC_DIALOGUE) {
            printf("You and your significant other are sitting on a hill overlooking a beautiful sunset. \n");
            printf("Your partner takes your hand and says: %s\n", romantic_messages[current_message_index]);
            current_message_index++;
            if (current_message_index >= MAX_ROMANTIC_MESSAGES) {
                current_message_index = 0;
            }
        } else if (current_scene == ADVENTURE_DIALOGUE) {
            printf("As you journey deeper into the forest, you come across a clearing with a babbling brook running through it. \n");
            printf("You see a figure in the distance, but they're too far away to make out. \n");
            printf("Do you want to approach them? (Y/N) ");
            char choice = getchar();
            if (choice == 'Y') {
                printf("You cautiously approach the figure, and to your surprise, it's a handsome prince! \n");
                printf("He introduces himself as Prince Charming and tells you that he's been searching for you everywhere. \n");
                printf("He says he has a special gift for you, but first, he needs your help to defeat the evil witch who has been terrorizing the land. \n");
                printf("Do you want to help Prince Charming? (Y/N) ");
                char choice = getchar();
                if (choice == 'Y') {
                    current_scene = ADVENTURE_DIALOGUE;
                } else {
                    printf("You decline Prince Charming's offer and continue on your own adventure. \n");
                }
            } else {
                printf("You decide not to approach the figure and continue on your own adventure. \n");
            }
        }
    }

    // Print a final message
    printf("Thank you for playing Romantic Adventure! \n");

    return 0;
}