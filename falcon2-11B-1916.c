//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24
#define PLAYER_HEIGHT 5

typedef struct {
    int x;
    int y;
} Coordinate;

void clear_screen() {
    system("clear");
}

void draw_player(Coordinate* player) {
    printf("  #######");
    printf("  # %d #", player->y);
    printf("  #######\n");
}

int main() {
    Coordinate player;
    player.x = 0;
    player.y = 12;

    srand(time(NULL));
    int random_number = rand() % 20;

    clear_screen();
    draw_player(&player);
    printf("You are at (%d, %d)\n", player.x, player.y);
    printf("The goal is to reach the %d floor.\n", random_number);

    while (1) {
        printf("> ");
        char input = getchar();
        if (input == 'q') {
            break;
        } else if (input == 'w') {
            player.y--;
        } else if (input =='s') {
            player.y++;
        } else if (input == 'a') {
            player.x--;
        } else if (input == 'd') {
            player.x++;
        }

        clear_screen();
        draw_player(&player);
        printf("You are at (%d, %d)\n", player.x, player.y);

        if (player.y == random_number) {
            printf("Congratulations, you reached the %d floor!\n", random_number);
            break;
        }
    }

    return 0;
}