//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: portable
/*
 * A simple table game example program in a portable style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
    char name[20];
    int score;
} Player;

void print_table(Player players[MAX_ROWS][MAX_COLS]) {
    printf("   A  B  C  D  E  F  G  H  I  J\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        printf("%c ", 'A' + i);
        for (int j = 0; j < MAX_COLS; j++) {
            if (players[i][j].score > 0) {
                printf("%c ", players[i][j].name[0]);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void add_player(Player players[MAX_ROWS][MAX_COLS], char *name, int row, int col) {
    if (players[row][col].score == 0) {
        players[row][col].score = 1;
        strcpy(players[row][col].name, name);
    }
}

void move_player(Player players[MAX_ROWS][MAX_COLS], char *name, int row, int col) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (players[i][j].score > 0 && strcmp(players[i][j].name, name) == 0) {
                players[i][j].score = 0;
                players[row][col].score = 1;
                strcpy(players[row][col].name, name);
                return;
            }
        }
    }
}

void remove_player(Player players[MAX_ROWS][MAX_COLS], char *name) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (players[i][j].score > 0 && strcmp(players[i][j].name, name) == 0) {
                players[i][j].score = 0;
                return;
            }
        }
    }
}

int main() {
    Player players[MAX_ROWS][MAX_COLS] = {0};
    char name[20];
    int row, col;

    while (1) {
        print_table(players);
        printf("Enter a command: ");
        scanf("%s %d %d", name, &row, &col);

        if (strcmp(name, "add") == 0) {
            add_player(players, name, row, col);
        } else if (strcmp(name, "move") == 0) {
            move_player(players, name, row, col);
        } else if (strcmp(name, "remove") == 0) {
            remove_player(players, name);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}