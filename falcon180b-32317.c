//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int drone_x = rand() % 10;
    int drone_y = rand() % 10;

    char map[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == drone_x && j == drone_y) {
                map[i][j] = 'D';
            } else if (i == 0 || i == 9 || j == 0 || j == 9) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }

    while (1) {
        system("clear");
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                printf("%c", map[i][j]);
            }
            printf("\n");
        }
        printf("Enter command (WASD): ");
        char command = getchar();
        if (command == 'w' && drone_y > 0) {
            drone_y--;
        } else if (command =='s' && drone_y < 9) {
            drone_y++;
        } else if (command == 'a' && drone_x > 0) {
            drone_x--;
        } else if (command == 'd' && drone_x < 9) {
            drone_x++;
        }
        map[drone_x][drone_y] = 'D';
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (i == drone_x && j == drone_y) {
                    map[i][j] = 'D';
                } else if (i == 0 || i == 9 || j == 0 || j == 9) {
                    map[i][j] = '#';
                } else {
                    map[i][j] = '.';
                }
            }
        }
    }

    return 0;
}