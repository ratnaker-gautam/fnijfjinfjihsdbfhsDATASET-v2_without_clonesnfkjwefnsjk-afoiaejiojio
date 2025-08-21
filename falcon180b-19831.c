//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} Vector2D;

void generateMap(char map[HEIGHT][WIDTH]);
void printMap(const char map[HEIGHT][WIDTH]);
int getRandomNumber(int min, int max);
Vector2D getRandomPosition(Vector2D min, Vector2D max);

int main() {
    srand(time(NULL));

    char map[HEIGHT][WIDTH];
    generateMap(map);
    printMap(map);

    return 0;
}

void generateMap(char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            map[i][j] = getRandomNumber(0, 2);
        }
    }
}

void printMap(const char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            switch (map[i][j]) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("#");
                    break;
                case 2:
                    printf("*");
                    break;
            }
        }
        printf("\n");
    }
}

int getRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

Vector2D getRandomPosition(Vector2D min, Vector2D max) {
    Vector2D position;
    position.x = getRandomNumber(min.x, max.x);
    position.y = getRandomNumber(min.y, max.y);
    return position;
}