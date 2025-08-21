//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_BALLS 10

typedef struct Ball {
    char number;
    struct Ball* next;
} Ball;

Ball* createBall(char number) {
    Ball* ball = malloc(sizeof(Ball));
    ball->number = number;
    ball->next = NULL;
    return ball;
}

void addBall(Ball* head, char number) {
    Ball* newBall = createBall(number);
    if (head == NULL) {
        head = newBall;
    } else {
        head->next = newBall;
    }
}

void playBingo(Ball* head) {
    int i, j, number, ballsWon = 0;
    char bingoCard[5][5] = {{0}};

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            bingoCard[i][j] = rand() % MAX_BALLS + 1;
        }
    }

    printf("Bingo Card:\n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    printf("Balls drawn:\n");
    for (i = 0; i < MAX_BALLS; i++) {
        number = rand() % MAX_BALLS + 1;
        printf("%d ", number);
    }

    printf("\n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (bingoCard[i][j] == number) {
                bingoCard[i][j] = -1;
                ballsWon++;
            }
        }
    }

    if (ballsWon > 0) {
        printf("Congratulations! You won %d balls!\n", ballsWon);
    } else {
        printf("Sorry, you did not win any balls.\n");
    }
}

int main() {
    playBingo(NULL);
    return 0;
}