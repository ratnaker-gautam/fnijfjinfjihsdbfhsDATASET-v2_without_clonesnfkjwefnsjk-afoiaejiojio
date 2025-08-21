//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_spaceship(int x, int y) {
    printf(" ");
    for (int i = 0; i < 10; i++) {
        if (i == x && y == 1) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void move_spaceship(int *x, int *y, int dx, int dy) {
    if (*x + dx >= 0 && *x + dx < 10) {
        *x += dx;
    }
    if (*y + dy >= 0 && *y + dy < 2) {
        *y += dy;
    }
}

int main() {
    srand(time(NULL));

    int player_x = 0;
    int player_y = 1;

    int enemy_x = rand() % 10;
    int enemy_y = rand() % 2;

    while (1) {
        system("clear");

        print_spaceship(player_x, player_y);
        if (enemy_y == 1) {
            print_spaceship(enemy_x, enemy_y);
        }

        int key = getchar();

        if (key == 'w' && player_y > 0) {
            move_spaceship(&player_x, &player_y, 0, -1);
        } else if (key =='s' && player_y < 1) {
            move_spaceship(&player_x, &player_y, 0, 1);
        } else if (key == 'a' && player_x > 0) {
            move_spaceship(&player_x, &player_y, -1, 0);
        } else if (key == 'd' && player_x < 9) {
            move_spaceship(&player_x, &player_y, 1, 0);
        }

        if (player_x == enemy_x && player_y == enemy_y) {
            printf("You collided with the enemy spaceship!\n");
            return 0;
        }
    }

    return 0;
}