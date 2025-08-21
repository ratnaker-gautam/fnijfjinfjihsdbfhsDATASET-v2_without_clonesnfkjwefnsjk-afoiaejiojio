//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>

#define MAP_WIDTH 28
#define MAP_HEIGHT 31

char map[MAP_HEIGHT][MAP_WIDTH] = {
    "##############################",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "##############################"
};

int main() {
    int x, y;
    char c;

    while (1) {
        system("cls");

        for (y = 0; y < MAP_HEIGHT; y++) {
            for (x = 0; x < MAP_WIDTH; x++) {
                printf("%c", map[y][x]);
            }
            printf("\n");
        }

        printf("Pac-Man: ");
        scanf(" %c", &c);

        switch (c) {
            case 'w':
                if (map[y - 1][x] != '#') {
                    map[y][x] = ' ';
                    map[y - 1][x] = '@';
                    y--;
                }
                break;
            case 's':
                if (map[y + 1][x] != '#') {
                    map[y][x] = ' ';
                    map[y + 1][x] = '@';
                    y++;
                }
                break;
            case 'a':
                if (map[y][x - 1] != '#') {
                    map[y][x] = ' ';
                    map[y][x - 1] = '@';
                    x--;
                }
                break;
            case 'd':
                if (map[y][x + 1] != '#') {
                    map[y][x] = ' ';
                    map[y][x + 1] = '@';
                    x++;
                }
                break;
        }
    }

    return 0;
}