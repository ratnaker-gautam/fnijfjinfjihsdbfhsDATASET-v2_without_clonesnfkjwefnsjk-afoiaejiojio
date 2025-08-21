//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char symbol;
    Position position;
} GameElement;

GameElement elements[HEIGHT][WIDTH];
int score = 0;

void initElements() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            elements[i][j].symbol = ' ';
            elements[i][j].position.x = j;
            elements[i][j].position.y = i;
        }
    }
}

void printElements() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", elements[i][j].symbol);
        }
        printf("\n");
    }
}

void moveElement(Position *position) {
    int dx, dy;
    dx = (rand() % WIDTH) - (WIDTH / 2);
    dy = (rand() % HEIGHT) - (HEIGHT / 2);
    position->x += dx;
    position->y += dy;
}

void updateElements() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            moveElement(&elements[i][j].position);
        }
    }
}

void checkCollision() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (elements[i][j].symbol == 'X') {
                if (elements[i][j].position.x == elements[i][j + 1].position.x &&
                        elements[i][j].position.y == elements[i][j + 1].position.y) {
                    elements[i][j].symbol = 'O';
                    elements[i][j + 1].symbol = 'O';
                    score++;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initElements();
    printElements();

    while (1) {
        updateElements();
        checkCollision();

        if (score == WIDTH * HEIGHT) {
            break;
        }
    }

    printf("You won! Your score is %d\n", score);
    return 0;
}