//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main() {
    char *text = "Hello, world!";
    int width = 100;
    int height = 100;
    int i, j;
    double angle, distance;

    // Create an empty canvas
    char canvas[width][height];
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Draw the text on the canvas
    int text_width = strlen(text);
    int text_height = 10;
    int text_x = (width - text_width) / 2;
    int text_y = (height - text_height) / 2;
    for (i = 0; i < text_width; i++) {
        for (j = 0; j < text_height; j++) {
            if (text[i] == ' ') {
                continue;
            }

            angle = (double)i / (double)text_width * M_PI * 2;
            distance = (double)j / (double)text_height * 50;

            int x = text_x + round(cos(angle) * distance);
            int y = text_y + round(sin(angle) * distance);

            canvas[x][y] = text[i];
        }
    }

    // Print the canvas to the console
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }

    return 0;
}