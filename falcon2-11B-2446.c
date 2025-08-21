//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int screen_width = 80;
    int screen_height = 50;
    int alien_speed = 2;
    int alien_width = 10;
    int alien_height = 10;
    int ship_width = 5;
    int ship_height = 10;
    int score = 0;

    int aliens[20];
    int ships[20];
    int ship_x = screen_width / 2 - ship_width / 2;
    int ship_y = screen_height - ship_height - 2;
    int alien_x[20];
    int alien_y[20];
    int num_aliens = 20;

    srand(time(NULL));

    for (int i = 0; i < num_aliens; i++) {
        aliens[i] = rand() % (screen_width - alien_width);
        alien_y[i] = rand() % (screen_height - alien_height);
    }

    for (int i = 0; i < num_aliens; i++) {
        ship_x = rand() % (screen_width - ship_width);
        ship_y = rand() % (screen_height - ship_height);
    }

    while (1) {
        printf("Score: %d\n", score);
        printf("-----------------------\n");

        for (int i = 0; i < screen_width; i++) {
            for (int j = 0; j < screen_height; j++) {
                if ((i == ship_x) && (j == ship_y)) {
                    printf("S");
                } else if (i >= alien_x[0] && i <= alien_x[0] + alien_width && j >= alien_y[0] && j <= alien_y[0] + alien_height) {
                    printf("A");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }

        printf("-----------------------\n");

        int bullet_x = ship_x + ship_width / 2 - 1;
        int bullet_y = ship_y + ship_height / 2 - 1;

        for (int i = 0; i < num_aliens; i++) {
            if (i == 0) {
                if (ships[i] == 1) {
                    ship_x = rand() % (screen_width - ship_width);
                    ship_y = rand() % (screen_height - ship_height);
                }
            } else if (ships[i] == 1) {
                if (ships[i] == 1) {
                    ships[i] = 0;
                    score++;
                    printf("Score: %d\n", score);
                }
            }
            if (ships[i] == 1) {
                ships[i] = 0;
                printf("You lost!\n");
                break;
            }
        }

        if (bullet_x >= 0 && bullet_x <= screen_width && bullet_y >= 0 && bullet_y <= screen_height) {
            if (bullet_y <= alien_y[0] + alien_height && alien_y[0] + alien_height >= bullet_y) {
                alien_y[0] = rand() % (screen_height - alien_height);
                alien_x[0] = rand() % (screen_width - alien_width);
            } else if (bullet_x >= alien_x[0] && bullet_x <= alien_x[0] + alien_width && bullet_y >= alien_y[0] && bullet_y <= alien_y[0] + alien_height) {
                alien_x[0] = rand() % (screen_width - alien_width);
                alien_y[0] = rand() % (screen_height - alien_height);
            }
        }

        if (ships[0] == 1) {
            for (int i = 0; i < num_aliens; i++) {
                if (i == 0) {
                    ships[i] = 1;
                    bullet_x = ship_x + ship_width / 2 - 1;
                    bullet_y = ship_y + ship_height / 2 - 1;
                }
            }
        }

        sleep(0.1);
    }

    return 0;
}