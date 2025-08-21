//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i,j,k;
    char map[10][10];
    
    // Generate a random map.
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (rand() % 2 == 0) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }

    // Place the player in the center of the map.
    map[5][5] = 'P';

    // Loop until the player reaches the exit.
    while (map[5][5] != 'E') {
        // Get the player's input.
        char input;
        scanf("%c", &input);

        // Move the player.
        switch (input) {
            case 'w':
                if (map[5-1][5] != '#') {
                    map[5][5] = '.';
                    map[5-1][5] = 'P';
                }
                break;
            case 's':
                if (map[5+1][5] != '#') {
                    map[5][5] = '.';
                    map[5+1][5] = 'P';
                }
                break;
            case 'a':
                if (map[5][5-1] != '#') {
                    map[5][5] = '.';
                    map[5][5-1] = 'P';
                }
                break;
            case 'd':
                if (map[5][5+1] != '#') {
                    map[5][5] = '.';
                    map[5][5+1] = 'P';
                }
                break;
        }

        // Print the map.
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 10; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }
    }

    // The player has reached the exit.
    printf("You win!\n");

    return 0;
}