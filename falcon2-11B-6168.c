//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_SCORE 100

// Variables
int keys[2] = {0, 0};
int score = 0;
int x = 0;

// Functions
void print_score() {
    printf("Score: %d\n", score);
}

int get_key() {
    int c;
    int k = -1;

    while ((c = getchar())!= '\n') {
        k = c;
    }

    return k;
}

void update_x(int k) {
    if (k == 'a') {
        x -= 1;
    } else if (k == 'd') {
        x += 1;
    }
}

void update_score() {
    if (x == WIDTH - 1) {
        score++;
    }
}

void new_frame() {
    printf("\033[2J");
    printf("\033[H");
    fflush(stdout);
}

void new_game() {
    srand(time(NULL));
    x = rand() % WIDTH;
    printf("Welcome to the game!\n");
    print_score();
    new_frame();
}

int main() {
    int k;

    while (1) {
        new_game();
        while (1) {
            k = get_key();
            update_x(k);
            update_score();
            new_frame();

            if (score >= MAX_SCORE) {
                break;
            }
        }

        printf("Game over!\n");
        printf("Score: %d\n", score);
        break;
    }

    return 0;
}