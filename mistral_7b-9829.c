//MISTRAL-7B DATASET v1.0 Category: Terminal Based Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define TREASURE 'X'
#define PLAYER 'O'

typedef struct {
    int x, y;
} position;

void init_map(char map[][COLS], int rows, int cols) {
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            map[i][j] = ' ';
        }
    }

    srand(time(NULL));
    map[rand() % rows][rand() % cols] = TREASURE;
}

void print_map(char map[][COLS], int rows, int cols) {
    int i, j;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("%c ", map[i][j]);
        }
        printf("\n");
    }
}

void find_treasure(char map[][COLS], position *pos) {
    int row, col;

    do {
        printf("Enter row and column to search: ");
        scanf("%d%d", &row, &col);

        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
            printf("Invalid coordinates. Try again.\n");
        }

        if (map[row][col] == ' ') {
            map[row][col] = PLAYER;
            *pos = (position){row, col};
        }

    } while (map[row][col] != TREASURE);
}

int main() {
    char map[ROWS][COLS];
    position pos;

    init_map(map, ROWS, COLS);
    print_map(map, ROWS, COLS);

    while (1) {
        find_treasure(map, &pos);
        printf("You found the treasure at (%d, %d)\n", pos.x, pos.y);
        map[pos.x][pos.y] = ' ';
        print_map(map, ROWS, COLS);

        if (ask_question()) {
            break;
        }
    }

    printf("Game Over. Press Enter to exit.\n");
    getchar();

    return 0;
}

int ask_question() {
    int answer;

    printf("Do you want to continue the game? (y/n)\n");
    scanf("%d", &answer);

    return answer != 'y';
}