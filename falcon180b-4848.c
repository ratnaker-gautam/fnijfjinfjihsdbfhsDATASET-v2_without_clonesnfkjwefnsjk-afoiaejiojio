//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLOR 255

int main() {
    int image[WIDTH][HEIGHT][3]; // Red, Green, Blue
    int x, y;
    int color;

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            image[x][y][0] = rand() % MAX_COLOR; // Random color for each pixel
            image[x][y][1] = rand() % MAX_COLOR;
            image[x][y][2] = rand() % MAX_COLOR;
        }
    }

    while (true) {
        printf("Enter command (q to quit): ");
        char command;
        scanf("%c", &command);

        if (command == 'q') {
            break;
        } else if (command == 'c') {
            printf("Enter color (0-255): ");
            scanf("%d", &color);

            printf("Enter x and y coordinates: ");
            scanf("%d %d", &x, &y);

            image[x][y][0] = color;
            image[x][y][1] = color;
            image[x][y][2] = color;
        } else if (command == 'f') {
            printf("Enter filter (g for grayscale, b for blur): ");
            char filter;
            scanf("%c", &filter);

            if (filter == 'g') {
                for (x = 0; x < WIDTH; x++) {
                    for (y = 0; y < HEIGHT; y++) {
                        int gray = (image[x][y][0] + image[x][y][1] + image[x][y][2]) / 3;
                        image[x][y][0] = gray;
                        image[x][y][1] = gray;
                        image[x][y][2] = gray;
                    }
                }
            } else if (filter == 'b') {
                for (x = 0; x < WIDTH; x++) {
                    for (y = 0; y < HEIGHT; y++) {
                        int sum = 0;
                        for (int i = -1; i <= 1; i++) {
                            for (int j = -1; j <= 1; j++) {
                                sum += image[x + i][y + j][0];
                            }
                        }
                        image[x][y][0] = sum / 9;
                        image[x][y][1] = sum / 9;
                        image[x][y][2] = sum / 9;
                    }
                }
            }
        }
    }

    return 0;
}