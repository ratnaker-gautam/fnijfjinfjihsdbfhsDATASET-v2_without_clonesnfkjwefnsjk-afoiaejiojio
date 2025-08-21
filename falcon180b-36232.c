//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int x, y;
} Point;

void embed(int **image, int width, int height, char *message, int length) {
    int i, j, k, value, index;
    Point *points;
    points = (Point *)malloc(sizeof(Point) * length);

    for (i = 0; i < length; i++) {
        points[i].x = rand() % width;
        points[i].y = rand() % height;
    }

    for (i = 0; i < length; i++) {
        value = message[i] - 'a';
        value = value * 256 / 5;
        index = value % 3;

        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                image[points[i].x + j - 1][points[i].y + k - 1] += index * (j == 0 || k == 0 || j == 2 || k == 2);
            }
        }
    }
}

char *extract(int **image, int width, int height) {
    int i, j, k, value;
    char *message = (char *)malloc(sizeof(char) * 26);

    for (i = 0; i < 26; i++) {
        value = 0;

        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                value += image[j][k] - (j == 0 || k == 0 || j == 2 || k == 2);
            }
        }

        message[i] = value * 5 + 'a';
    }

    return message;
}

int main() {
    int width, height, i, j;
    char *message = "Hello, world!";
    int length = strlen(message);
    int **image = (int **)malloc(sizeof(int *) * height);

    for (i = 0; i < height; i++) {
        image[i] = (int *)malloc(sizeof(int) * width);
    }

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            image[i][j] = rand() % 256;
        }
    }

    embed(image, width, height, message, length);

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    char *extracted = extract(image, width, height);

    printf("Extracted message: %s\n", extracted);

    for (i = 0; i < height; i++) {
        free(image[i]);
    }
    free(image);

    return 0;
}