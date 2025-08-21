//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 21
#define HEIGHT 21

int image[HEIGHT][WIDTH];

void init_image()
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = 0;
        }
    }
}

void draw_image(int x, int y, int color)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        image[y][x] = color;
    }
}

void print_image()
{
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (image[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main()
{
    init_image();
    int x = 0, y = 0;

    while (1) {
        int c = getchar();
        if (c == '\n') {
            x = 0;
            y++;
        } else if (c == '\r') {
            x = 0;
            y--;
        } else if (c == 'q') {
            break;
        } else if (c >= '0' && c <= '9') {
            draw_image(x, y, c - '0');
            x++;
        }
    }

    print_image();

    return 0;
}