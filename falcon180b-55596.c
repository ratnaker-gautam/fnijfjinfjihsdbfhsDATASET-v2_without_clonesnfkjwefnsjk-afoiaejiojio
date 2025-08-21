//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int width = 80;
    int height = 50;
    char map[height][width];
    int playerx = 0;
    int playery = 0;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            map[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }

    map[0][0] = '.';
    map[height - 1][width - 1] = '#';

    while (1) {
        system("clear");
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                printf("%c", map[i][j]);
            }
        }

        if (map[playerx][playery] == '#') {
            printf("\nYou hit a wall!");
        } else {
            printf("\nYou can move here.");
        }

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                if (playerx > 0 && map[playerx - 1][playery]!= '#') {
                    playerx--;
                }
                break;
            case's':
                if (playerx < height - 1 && map[playerx + 1][playery]!= '#') {
                    playerx++;
                }
                break;
            case 'a':
                if (playery > 0 && map[playerx][playery - 1]!= '#') {
                    playery--;
                }
                break;
            case 'd':
                if (playery < width - 1 && map[playerx][playery + 1]!= '#') {
                    playery++;
                }
                break;
            default:
                break;
        }

        if (map[playerx][playery] == '#') {
            printf("\nYou hit a wall!");
        } else {
            printf("\nYou can move here.");
        }
    }

    return 0;
}