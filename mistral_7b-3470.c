//MISTRAL-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GALAXY_WIDTH 25
#define GALAXY_HEIGHT 15

typedef struct {
    int x, y;
} Position;

typedef struct {
    char name[20];
    int resources;
} Planet;

Position player;
Planet galaxy[GALAXY_WIDTH][GALAXY_HEIGHT];

void init_galaxy() {
    for (int i = 0; i < GALAXY_WIDTH; i++) {
        for (int j = 0; j < GALAXY_HEIGHT; j++) {
            strcpy(galaxy[i][j].name, "Unnamed Planet");
            galaxy[i][j].resources = rand() % 100;
        }
    }
}

void print_galaxy() {
    for (int i = 0; i < GALAXY_WIDTH; i++) {
        for (int j = 0; j < GALAXY_HEIGHT; j++) {
            printf("%-20s %d", galaxy[i][j].name, galaxy[i][j].resources);
            if (i == player.x && j == player.y) {
                printf(" (You are here)");
            }
            printf("\n");
        }
    }
}

void move_player(int dx, int dy) {
    player.x += dx;
    player.y += dy;
}

int main() {
    srand(time(NULL));

    Position start = {12, 7};
    player = start;

    init_galaxy();

    printf("===============\n");
    printf("| Space Adventure |\n");
    printf("===============\n\n");

    while (1) {
        print_galaxy();
        printf("\nYour current position: (%d, %d)\n", player.x, player.y);
        printf("\nCommands:\n");
        printf("  w: Move up\n");
        printf("  s: Move down\n");
        printf("  a: Move left\n");
        printf("  d: Move right\n");
        printf("  m: Mine resources\n");
        printf("  q: Quit\n");

        char command;
        scanf(" %c", &command);

        switch (command) {
            case 'w':
                move_player(0, -1);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 'd':
                move_player(1, 0);
                break;
            case 'm':
                if (galaxy[player.x][player.y].resources > 0) {
                    galaxy[player.x][player.y].resources--;
                    printf("You mined %d resources.\n", galaxy[player.x][player.y].resources);
                } else {
                    printf("This planet is depleted.\n");
                }
                break;
            case 'q':
                printf("Thanks for playing Space Adventure.\n");
                return 0;
            default:
                printf("Invalid command.\n");
        }
    }

    return 0;
}