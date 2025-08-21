//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TABLE_ROWS 10
#define TABLE_COLS 10
#define PLAYER_NAME_LEN 20

typedef struct {
    char name[PLAYER_NAME_LEN];
    int score;
} player_t;

player_t players[TABLE_ROWS][TABLE_COLS];
int num_players = 0;

void init_game() {
    int i, j;
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            players[i][j].score = 0;
            players[i][j].name[0] = '\0';
        }
    }
    num_players = 0;
}

void add_player(char *name) {
    int i, j;
    for (i = 0; i < TABLE_ROWS; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            if (players[i][j].name[0] == '\0') {
                strcpy(players[i][j].name, name);
                players[i][j].score = 0;
                num_players++;
                break;
            }
        }
        if (j == TABLE_COLS) {
            printf("Error: No more spaces available in the table\n");
            return;
        }
    }
}

void roll_dice() {
    int i, j;
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            if (players[i][j].name[0] != '\0') {
                int roll = (rand() % 6) + 1;
                players[i][j].score += roll;
                printf("%s rolled %d\n", players[i][j].name, roll);
            }
        }
    }
}

void print_scores() {
    int i, j;
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < TABLE_COLS; j++) {
            if (players[i][j].name[0] != '\0') {
                printf("%s: %d\n", players[i][j].name, players[i][j].score);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();

    char name[PLAYER_NAME_LEN];
    printf("Welcome to the table game!\n");

    while (1) {
        printf("Add player (enter 'q' to quit): ");
        fgets(name, PLAYER_NAME_LEN, stdin);
        add_player(name);

        roll_dice();

        printf("Print scores (enter 'p' to print): ");
        char c = getchar();
        if (c == 'p') {
            print_scores();
        }
    }

    return 0;
}