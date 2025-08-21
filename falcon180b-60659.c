//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char name[20];
    int score;
} player_t;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
    int found;
} word_t;

int num_players = 0;
player_t players[MAX_PLAYERS];
int num_words = 0;
word_t words[MAX_WORDS];

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Error: too many players\n");
        return;
    }
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void add_word(char* word) {
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        return;
    }
    strcpy(words[num_words].word, word);
    words[num_words].length = strlen(word);
    words[num_words].found = 0;
    num_words++;
}

void start_game() {
    int i, j, k;
    char input[MAX_WORD_LENGTH];
    for (i = 0; i < num_players; i++) {
        players[i].score = 0;
    }
    for (i = 0; i < num_words; i++) {
        words[i].found = 0;
    }
    for (i = 0; i < num_players; i++) {
        printf("Player %d, press enter to start\n", i+1);
        fgets(input, MAX_WORD_LENGTH, stdin);
    }
    for (i = 0; i < num_words; i++) {
        printf("Word %d: ", i+1);
        fgets(input, MAX_WORD_LENGTH, stdin);
        for (j = 0; j < strlen(input); j++) {
            input[j] = tolower(input[j]);
        }
        strcpy(words[i].word, input);
        words[i].length = strlen(input);
    }
    for (i = 0; i < num_words; i++) {
        for (j = 0; j < num_players; j++) {
            printf("Player %d, find %s in ", j+1, words[i].word);
            fgets(input, MAX_WORD_LENGTH, stdin);
            k = 0;
            while (k < strlen(input) && words[i].found == 0) {
                if (tolower(input[k]) == tolower(words[i].word[k])) {
                    k++;
                } else {
                    words[i].found = 1;
                }
            }
            if (words[i].found == 0) {
                players[j].score++;
            }
        }
    }
    for (i = 0; i < num_players; i++) {
        printf("Player %d score: %d\n", i+1, players[i].score);
    }
}

int main() {
    int i;
    char name[20];
    printf("Enter your name: ");
    fgets(name, 20, stdin);
    add_player(name);
    while (num_players < 2) {
        printf("Waiting for more players...\n");
        sleep(1);
    }
    start_game();
    return 0;
}