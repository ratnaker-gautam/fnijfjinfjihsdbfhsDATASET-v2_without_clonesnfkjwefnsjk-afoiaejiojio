//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PLAYERS 10
#define MAX_LINE_LENGTH 80
#define MAX_WORD_LENGTH 20

typedef struct {
    char name[MAX_LINE_LENGTH];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players;
char input_buffer[MAX_LINE_LENGTH];

void init_player(Player* player) {
    strcpy(player->name, "");
    player->score = 0;
}

bool is_palindrome(const char* word) {
    int length = strlen(word);
    for (int i = 0; i < length / 2; i++) {
        if (tolower(word[i])!= tolower(word[length - i - 1])) {
            return false;
        }
    }
    return true;
}

int main() {
    printf("Welcome to the Palindrome Checker multiplayer game!\n");
    printf("Please enter your name: ");
    fgets(input_buffer, MAX_LINE_LENGTH, stdin);
    strcpy(players[0].name, input_buffer);
    num_players = 1;

    while (true) {
        printf("\n%s's turn\n", players[0].name);
        printf("Enter a word: ");
        fgets(input_buffer, MAX_LINE_LENGTH, stdin);
        char* word = strtok(input_buffer, " ");
        if (word == NULL) {
            printf("Invalid input. Please try again.\n");
            continue;
        }
        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Word is too long. Please try again.\n");
            continue;
        }
        bool is_palindrome_word = is_palindrome(word);
        if (is_palindrome_word) {
            players[0].score++;
            printf("The word '%s' is a palindrome! You earned 1 point.\n", word);
        } else {
            printf("The word '%s' is not a palindrome.\n", word);
        }
    }

    return 0;
}