//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void draw_ball(int x, int y) {
    int i;
    for (i = 0; i < 4; i++) {
        printf("+");
    }
    printf("\n");
    for (i = 0; i < 4; i++) {
        printf("-");
    }
    printf("\n");
    printf("|");
    for (i = 0; i < 4; i++) {
        printf(" ");
    }
    printf("\n");
    printf("|");
    for (i = 0; i < 4; i++) {
        printf(" ");
    }
    printf("\n");
    printf("|");
    for (i = 0; i < 4; i++) {
        printf(" ");
    }
    printf("\n");
    printf("|");
    for (i = 0; i < 4; i++) {
        printf(" ");
    }
    printf("\n");
    printf("|");
    for (i = 0; i < 4; i++) {
        printf(" ");
    }
    printf("\n");
    printf("+");
    for (i = 0; i < 4; i++) {
        printf("-");
    }
    printf("\n");
}

int main() {
    int x, y, dx, dy;
    int score = 0;
    srand(time(NULL));
    while (1) {
        draw_ball(1, 1);
        printf("Score: %d\n", score);
        printf("Press ENTER to continue...\n");
        scanf("%s", "");
        x = rand() % (800 - 4) + 1;
        y = rand() % (600 - 4) + 1;
        dx = rand() % (3 - 1) + 1;
        dy = rand() % (3 - 1) + 1;
        do {
            draw_ball(x, y);
            x += dx;
            y += dy;
            score++;
        } while (x >= 800 || x < 1 || y >= 600 || y < 1);
        x = 1;
        y = 1;
        dx = -dx;
        dy = -dy;
    }
    return 0;
}