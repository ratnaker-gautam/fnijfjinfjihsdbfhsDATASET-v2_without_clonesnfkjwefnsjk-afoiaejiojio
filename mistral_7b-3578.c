//MISTRAL-7B DATASET v1.0 Category: Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point top_left, bottom_right;
} Rectangle;

void print_rectangle(const Rectangle *rect) {
    int i, j;
    for (i = rect->top_left.y; i < rect->bottom_right.y; ++i) {
        for (j = rect->top_left.x; j < rect->bottom_right.x; ++j) {
            putchar('*');
        }
        putchar('\n');
    }
}

Point random_point() {
    return (Point) {
        .x = rand() % MAX_SIZE,
        .y = rand() % MAX_SIZE
    };
}

Rectangle random_rectangle() {
    Point top_left = random_point();
    Point bottom_right = (Point) {
        .x = top_left.x + rand() % (MAX_SIZE - top_left.x) + 1,
        .y = top_left.y + rand() % (MAX_SIZE - top_left.y) + 1
    };
    return (Rectangle) {
        .top_left = top_left,
        .bottom_right = bottom_right
    };
}

int main() {
    srand(time(NULL));

    Rectangle my_rect;
    do {
        my_rect = random_rectangle();
        print_rectangle(&my_rect);
    } while (my_rect.bottom_right.x + my_rect.bottom_right.y > MAX_SIZE * 2);

    printf("Generated rectangle: (%d, %d) - (%d, %d)\n",
        my_rect.top_left.x, my_rect.top_left.y,
        my_rect.bottom_right.x, my_rect.bottom_right.y);

    return EXIT_SUCCESS;
}