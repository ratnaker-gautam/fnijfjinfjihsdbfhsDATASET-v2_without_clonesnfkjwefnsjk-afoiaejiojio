//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_ROWS 10
#define MAX_COLS 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char name[100];
    int color;
    Position position;
} Car;

Car cars[MAX_ROWS][MAX_COLS];

void draw_grid() {
    printf("   A B C D E F G H I J\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%3d", i + 1);
            if (i == 9) {
                printf(" ");
            } else {
                printf("|");
            }
            printf("%3d", j + 1);
            if (j == 9) {
                printf(" ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("   A B C D E F G H I J\n");
}

void move_cars() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int row = cars[i][j].position.y;
            int col = cars[i][j].position.x;
            switch (row - col) {
                case 1:
                    if (row < 9) {
                        cars[i][j].position.y++;
                    } else {
                        cars[i][j].position.y = 0;
                    }
                    break;
                case 2:
                    if (row < 9) {
                        cars[i][j].position.y--;
                    } else {
                        cars[i][j].position.y = MAX_ROWS - 1;
                    }
                    break;
                case 3:
                    if (col < 9) {
                        cars[i][j].position.x++;
                    } else {
                        cars[i][j].position.x = 0;
                    }
                    break;
                case 4:
                    if (col < 9) {
                        cars[i][j].position.x--;
                    } else {
                        cars[i][j].position.x = MAX_COLS - 1;
                    }
                    break;
            }
        }
    }
}

void main() {
    draw_grid();
    printf("Enter cars (name, color, position):\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            char name[100];
            int color;
            scanf("%s %d %d %d", name, &color, &cars[i][j].position.x, &cars[i][j].position.y);
        }
    }
    printf("Enter commands:\n");
    while (1) {
        char command;
        scanf("%c", &command);
        switch (command) {
            case 'D':
                draw_grid();
                break;
            case 'M':
                move_cars();
                break;
            case 'Q':
                exit(0);
            default:
                printf("Invalid command\n");
        }
    }
}