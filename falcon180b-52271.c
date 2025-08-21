//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLOUDS 20
#define WIDTH 80
#define HEIGHT 20

typedef struct {
    int x;
    int y;
    char shape;
} Cloud;

Cloud clouds[MAX_CLOUDS];
int num_clouds = 0;

void init_clouds() {
    srand(time(NULL));
    for (int i = 0; i < MAX_CLOUDS; i++) {
        clouds[i].x = rand() % WIDTH;
        clouds[i].y = HEIGHT - 1;
        clouds[i].shape = '.';
    }
    num_clouds = rand() % MAX_CLOUDS;
}

void move_clouds() {
    for (int i = 0; i < num_clouds; i++) {
        clouds[i].x++;
        if (clouds[i].x >= WIDTH) {
            clouds[i].x = 0;
            clouds[i].y--;
        }
    }
}

void draw_clouds() {
    for (int i = 0; i < num_clouds; i++) {
        printf("%c", clouds[i].shape);
    }
}

int main() {
    init_clouds();

    while (1) {
        system("clear");
        printf("It's a beautiful day with %d clouds in the sky!\n", num_clouds);
        draw_clouds();
        printf("\nPress any key to continue...");
        getchar();
        move_clouds();
    }

    return 0;
}