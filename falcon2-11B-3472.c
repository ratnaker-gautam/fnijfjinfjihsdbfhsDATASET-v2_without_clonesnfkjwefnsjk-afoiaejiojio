//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 50

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Rect;

Rect create_rect(int x, int y, int width, int height) {
    Rect rect;
    rect.x = x;
    rect.y = y;
    rect.width = width;
    rect.height = height;
    return rect;
}

void draw_rect(Rect rect) {
    printf(" ");
    for (int i = 0; i < rect.width; i++) {
        printf("#");
    }
    printf("\n");
}

void draw_screen() {
    printf("  ## ### ### ### ##  \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" #   #  #  #  #  #   # \n");
    printf(" ##  ## ### ### ##  ## \n");
}

int main() {
    srand(time(NULL));

    Rect ship = create_rect(SCREEN_WIDTH/2, SCREEN_HEIGHT - 1, 5, 1);
    Rect bullet = create_rect(SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1, 1, 1);

    while (1) {
        draw_screen();
        draw_rect(ship);
        draw_rect(bullet);
        printf("Score: %d\n", rand() % 100);
        printf("Press ESC to quit\n");
        scanf(" ");
    }

    return 0;
}