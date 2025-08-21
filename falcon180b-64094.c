//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice;
    int score = 0;
    int lives = 3;
    int level = 1;

    printf("Welcome to the Space Adventure!\n");
    printf("You have %d lives.\n", lives);

    while (lives > 0) {
        system("clear");
        printf("Level %d\n", level);
        printf("Score: %d\n", score);
        printf("Lives: %d\n", lives);

        int enemy_x, enemy_y;
        int enemy_speed_x = rand() % 3 - 1;
        int enemy_speed_y = rand() % 3 - 1;
        enemy_x = -10 + rand() % 20;
        enemy_y = -10 + rand() % 20;

        int player_x = 10;
        int player_y = 10;
        int player_speed_x = 0;
        int player_speed_y = 0;

        while (lives > 0 && level == 1) {
            system("clear");
            printf("Level %d\n", level);
            printf("Score: %d\n", score);
            printf("Lives: %d\n", lives);

            if (player_x > enemy_x && player_speed_x == 0) {
                player_speed_x = -1;
            } else if (player_x < enemy_x && player_speed_x == 0) {
                player_speed_x = 1;
            }

            if (player_y > enemy_y && player_speed_y == 0) {
                player_speed_y = -1;
            } else if (player_y < enemy_y && player_speed_y == 0) {
                player_speed_y = 1;
            }

            player_x += player_speed_x;
            player_y += player_speed_y;

            if (player_x >= enemy_x && player_y >= enemy_y && player_x <= enemy_x + 10 && player_y <= enemy_y + 10) {
                printf("You hit the enemy!\n");
                score++;
            } else if (enemy_x >= player_x && enemy_y >= player_y && enemy_x <= player_x + 10 && enemy_y <= player_y + 10) {
                printf("The enemy hit you!\n");
                lives--;
            }

            if (lives <= 0) {
                printf("Game over. Your score is %d.\n", score);
                break;
            }

            usleep(100000);
        }

        if (lives <= 0) {
            break;
        }

        level++;
        score = 0;
    }

    return 0;
}