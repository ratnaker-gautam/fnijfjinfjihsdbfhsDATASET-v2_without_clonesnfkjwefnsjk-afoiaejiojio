//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct {
    char name[20];
    char bingo[NUM_ROWS][NUM_COLS];
    int score;
} Player;

void generate_bingo_cards(Player *players, int num_players) {
    int i, j, k;
    char *numbers[NUM_ROWS][NUM_COLS] = {
        {"B-2", "I-12", "N-9", "G-16", "O-22"},
        {"B-11", "I-19", "N-16", "G-20", "O-14"},
        {"B-21", "I-7", "N-10", "G-13", "O-17"},
        {"B-5", "I-13", "N-17", "G-22", "O-8"},
        {"B-18", "I-14", "N-15", "G-24", "O-10"}
    };

    srand(time(NULL));

    for (i = 0; i < num_players; i++) {
        for (j = 0; j < NUM_ROWS; j++) {
            for (k = 0; k < NUM_COLS; k++) {
                players[i].bingo[j][k] = numbers[rand() % 5][rand() % 5];
            }
        }
    }
}

void print_bingo_cards(Player *players, int num_players) {
    int i, j;

    for (i = 0; i < num_players; i++) {
        printf("%s's Bingo Card:\n", players[i].name);
        for (j = 0; j < NUM_ROWS; j++) {
            printf("%s %s %s %s %s\n", players[i].bingo[j][0], players[i].bingo[j][1], players[i].bingo[j][2], players[i].bingo[j][3], players[i].bingo[j][4]);
        }
        printf("\n");
    }
}

void check_bingo(Player *players, int num_players) {
    int i, j, k, l;
    int card[NUM_ROWS][NUM_COLS];

    for (i = 0; i < num_players; i++) {
        for (j = 0; j < NUM_ROWS; j++) {
            for (k = 0; k < NUM_COLS; k++) {
                card[j][k] = players[i].bingo[j][k];
            }
        }

        for (j = 0; j < NUM_ROWS; j++) {
            for (k = 0; k < NUM_COLS; k++) {
                for (l = 0; l < NUM_ROWS; l++) {
                    if (card[j][k] == card[l][k]) {
                        players[i].score++;
                    }
                }
            }
        }

        for (j = 0; j < NUM_ROWS; j++) {
            for (k = 0; k < NUM_COLS; k++) {
                for (l = 0; l < NUM_COLS; l++) {
                    if (card[j][k] == card[j][l]) {
                        players[i].score++;
                    }
                }
            }
        }
    }
}

int main() {
    int i;
    Player players[5];

    generate_bingo_cards(players, 5);
    print_bingo_cards(players, 5);
    check_bingo(players, 5);

    for (i = 0; i < 5; i++) {
        printf("%s's score is %d\n", players[i].name, players[i].score);
    }

    return 0;
}