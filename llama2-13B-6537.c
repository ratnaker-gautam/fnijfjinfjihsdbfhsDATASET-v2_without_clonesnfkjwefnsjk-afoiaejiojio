//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    char name[20];
    int health;
    int score;
} player_t;

player_t player[2];

void init_game() {
    for (int i = 0; i < 2; i++) {
        player[i].name[0] = 'A' + i;
        player[i].health = 100;
        player[i].score = 0;
    }
}

void update_game() {
    for (int i = 0; i < 2; i++) {
        if (player[i].health <= 0) {
            player[i].name[0] = 'X';
            player[i].score = -100;
        }
        player[i].health -= 2;
    }
}

void draw_game() {
    for (int i = 0; i < 2; i++) {
        printf("%c: %d\n", player[i].name, player[i].score);
    }
    printf("Health: %d\n", player[0].health);
}

int main() {
    init_game();

    while (1) {
        update_game();
        draw_game();
        printf("Enter a key (A/X): ");
        char key = getchar();

        if (key == 'A') {
            player[0].score++;
        } else if (key == 'X') {
            player[1].score++;
        }

        if (player[0].score > player[1].score) {
            printf("Player 1 wins!\n");
            break;
        } else if (player[1].score > player[0].score) {
            printf("Player 2 wins!\n");
            break;
        }
    }

    return 0;
}