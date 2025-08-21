//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_MESSAGE_LEN 50

// Define a struct to hold the player's name and message
typedef struct {
    char name[MAX_NAME_LEN];
    char message[MAX_MESSAGE_LEN];
} player_info_t;

// Define an array to store the player's information
player_info_t players[5];

// Function to print the player's name and message
void print_player(player_info_t *player) {
    printf("--- %s ---\n", player->name);
    printf("Message: %s\n", player->message);
}

// Function to get the player's name and message
void get_player_info(player_info_t *player) {
    printf("Enter your name: ");
    scanf("%19s", player->name);
    printf("Enter your message: ");
    scanf("%49s", player->message);
}

// Function to play the game
void play_game() {
    int i, j;
    char guess;

    // Initialize the game board
    for (i = 0; i < 5; i++) {
        players[i].name[0] = '\0';
        players[i].message[0] = '\0';
    }

    // Game loop
    for (i = 0; i < 5; i++) {
        // Print the current player's name and message
        print_player(&players[i]);

        // Get the next player's name and message
        get_player_info(&players[i]);

        // Check if the player has won the game
        if (strcmp(players[i].name, players[0].name) == 0) {
            printf("Congratulations, you have won the game! \n");
            break;
        }

        // Check if the player has lost the game
        if (strcmp(players[i].name, players[4].name) == 0) {
            printf("Sorry, you have lost the game. \n");
            break;
        }

        // Guess the next letter
        guess = (char)('A' + (rand() % 26));

        // Check if the guessed letter is in the word
        for (j = 0; j < strlen(players[i].message); j++) {
            if (guess == players[i].message[j]) {
                // If the guessed letter is in the word, print the correct letter
                printf("Great guess! The letter %c is in the word. \n", guess);
                break;
            }
        }

        // If the guessed letter is not in the word, print the incorrect letter
        if (j == strlen(players[i].message)) {
            printf("Oops, the letter %c is not in the word. \n", guess);
        }
    }
}

int main() {
    srand(time(0));
    play_game();
    return 0;
}