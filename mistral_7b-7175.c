//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define THUNDER_PERCENTAGE 5

typedef struct {
    int temperature;
    char weather;
} Cell;

void print_board(Cell board[WIDTH][HEIGHT]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[j][i].weather == 'S')
                printf("%3c%3C", board[j][i].temperature, '^');
            else if (board[j][i].weather == 'R')
                printf("%3c%3C", board[j][i].temperature, '.');
            else if (board[j][i].weather == 'T')
                printf("%3c%3C", board[j][i].temperature, '!');
            else
                printf("%3d", board[j][i].temperature);
        }
        printf("\n");
    }
}

void thunderstorm(Cell board[WIDTH][HEIGHT]) {
    srand(time(NULL));

    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (rand() % 100 < THUNDER_PERCENTAGE && board[i][j].temperature > 25) {
                board[i][j].weather = 'T';

                int thunder_x, thunder_y;
                do {
                    thunder_x = rand() % WIDTH;
                    thunder_y = rand() % HEIGHT;
                } while (thunder_x == i || thunder_y == j);

                board[thunder_x][thunder_y].temperature -= 10;
                board[thunder_x][thunder_y].weather = 'R';
            }
        }
    }
}

int main() {
    Cell board[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j].temperature = rand() % 31 + 10;
            board[i][j].weather = ' ';
        }
    }

    for (int day = 1; day <= 5; day++) {
        printf("\nDay %d:\n", day);
        print_board(board);
        thunderstorm(board);
        sleep(1); // simulate a second passing
    }

    return 0;
}