//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

struct point {
    int x;
    int y;
};

struct game {
    struct point player;
    struct point enemy;
    int score[2];
};

struct game g;

void init_game(void) {
    g.player.x = WIDTH / 2;
    g.player.y = HEIGHT / 2;
    g.enemy.x = WIDTH / 2;
    g.enemy.y = HEIGHT / 2;
    g.score[0] = 0;
    g.score[1] = 0;
}

void update_game(void) {
    int dx, dy;

    // Update player movement
    if (g.player.x > g.enemy.x) {
        dx = -1;
    } else if (g.player.x < g.enemy.x) {
        dx = 1;
    } else {
        dx = 0;
    }

    if (g.player.y > g.enemy.y) {
        dy = -1;
    } else if (g.player.y < g.enemy.y) {
        dy = 1;
    } else {
        dy = 0;
    }

    g.player.x += dx;
    g.player.y += dy;

    // Update enemy movement
    if (g.enemy.x > g.player.x) {
        g.enemy.x -= dx;
    } else if (g.enemy.x < g.player.x) {
        g.enemy.x += dx;
    }

    if (g.enemy.y > g.player.y) {
        g.enemy.y -= dy;
    } else if (g.enemy.y < g.player.y) {
        g.enemy.y += dy;
    }
}

void draw_game(void) {
    int x, y;

    // Draw game board
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            printf(" ");
        }
        printf("\n");
    }

    // Draw player
    printf("P: (%d, %d)", g.player.x, g.player.y);

    // Draw enemy
    printf("E: (%d, %d)", g.enemy.x, g.enemy.y);

    // Draw score
    printf("S: %d", g.score[0]);
}

int main(void) {
    srand(time(NULL));

    init_game();

    while (1) {
        update_game();
        draw_game();
        getchar();
    }

    return 0;
}