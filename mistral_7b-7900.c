//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: Dennis Ritchie
#include <stdio.h>
#define WIDTH 25
#define HEIGHT 25

void draw_pixel(int canvas[WIDTH][HEIGHT], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[x][y] = color;
    }
}

int main() {
    int canvas[WIDTH][HEIGHT];
    char input;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[j][i] = ' ';
        }
    }

    printf("Create a pixel art by entering coordinates and color (R/G/B):\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            scanf("%c", &input);
            if (input == 'R' || input == 'G' || input == 'B') {
                draw_pixel(canvas, j, i, input);
                if (input != 'R' && input != 'G') {
                    scanf("%c", &input);
                    if (input >= '0' && input <= '9') {
                        int value = input - '0';
                        while (input != ',' && input != '\n') {
                            scanf("%c", &input);
                            if (input >= '0' && input <= '9') {
                                value = value * 16 + (input - '0');
                            }
                        }
                        draw_pixel(canvas, j, i, input == 'B' ? (char)value : (input == 'G' ? 'G' : 'R'));
                    }
                }
            } else {
                printf("Invalid input! Please enter a valid color code (R/G/B) followed by an optional number (for RGB) and a comma.\n");
                i--;
                break;
            }
        }
    }

    printf("Generated pixel art:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[j][i]);
        }
        printf("\n");
    }

    return 0;
}