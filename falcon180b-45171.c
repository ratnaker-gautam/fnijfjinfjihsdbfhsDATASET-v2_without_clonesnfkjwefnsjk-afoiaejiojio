//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define HEIGHT 200
#define WIDTH 200

int main() {
    srand(time(NULL));
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    printf("Enter 1 to flip the image horizontally.\n");
    printf("Enter 2 to flip the image vertically.\n");
    printf("Enter 3 to change the brightness of the image.\n");
    printf("Enter 4 to change the contrast of the image.\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH / 2; j++) {
                    int temp = image[i][j];
                    image[i][j] = image[i][WIDTH - j - 1];
                    image[i][WIDTH - j - 1] = temp;
                }
            }
            break;
        case 2:
            for (int i = 0; i < HEIGHT / 2; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    int temp = image[i][j];
                    image[i][j] = image[HEIGHT - i - 1][j];
                    image[HEIGHT - i - 1][j] = temp;
                }
            }
            break;
        case 3:
            printf("Enter the amount of brightness to change (0-100): ");
            int brightness;
            scanf("%d", &brightness);
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    int new_value = (int) ((double) image[i][j] * (brightness / 100.0) + 0.5);
                    if (new_value < 0) {
                        new_value = 0;
                    } else if (new_value > 255) {
                        new_value = 255;
                    }
                    image[i][j] = new_value;
                }
            }
            break;
        case 4:
            printf("Enter the amount of contrast to change (0-100): ");
            int contrast;
            scanf("%d", &contrast);
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    int new_value = (int) ((double) image[i][j] * (contrast / 100.0) + 0.5);
                    if (new_value < 0) {
                        new_value = 0;
                    } else if (new_value > 255) {
                        new_value = 255;
                    }
                    image[i][j] = new_value;
                }
            }
            break;
        default:
            printf("Invalid choice.\n");
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}