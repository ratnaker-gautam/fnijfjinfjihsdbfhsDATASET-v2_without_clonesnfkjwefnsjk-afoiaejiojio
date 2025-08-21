//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_spaceship(int x, int y) {
    printf(" %c ", 219);
    for (int i = 0; i < 4; i++) {
        printf("  ");
    }
    printf(" %c \n", 220);
}

void print_planet(int x, int y) {
    printf(" %c ", 219);
    for (int i = 0; i < 3; i++) {
        printf("  ");
    }
    printf(" %c \n", 220);
}

void print_starfield(int x, int y) {
    printf(" %c ", 218);
    for (int i = 0; i < 5; i++) {
        printf("  ");
    }
    printf(" %c \n", 191);
}

int main() {
    srand(time(NULL));
    int player_x = rand() % 20 + 1;
    int player_y = rand() % 10 + 1;
    int score = 0;
    int game_over = 0;

    while (!game_over) {
        system("clear");

        print_starfield(0, 0);
        print_spaceship(player_x, player_y);

        int event = rand() % 3;

        switch (event) {
            case 0:
                printf("You have encountered an asteroid field!\n");
                score += 10;
                break;
            case 1:
                printf("You have found a hidden planet!\n");
                score += 20;
                break;
            case 2:
                printf("You have been attacked by pirates!\n");
                score -= 5;
                break;
            default:
                break;
        }

        if (score <= 0) {
            game_over = 1;
        }

        printf("Score: %d\n", score);
    }

    return 0;
}