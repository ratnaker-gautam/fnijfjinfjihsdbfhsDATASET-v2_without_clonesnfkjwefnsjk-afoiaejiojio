//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int dir;
    int speed;
} enemy;

typedef struct {
    point pos;
    int dir;
    int speed;
    int shots;
} player;

typedef struct {
    int width, height;
    enemy enemies[100];
    int num_enemies;
    player player;
    int score;
} game;

void init_game(game *g) {
    g->width = 640;
    g->height = 480;
    g->num_enemies = 100;
    for (int i = 0; i < g->num_enemies; i++) {
        g->enemies[i].pos.x = rand() % g->width;
        g->enemies[i].pos.y = rand() % g->height;
        g->enemies[i].dir = rand() % 2 ? 1 : -1;
        g->enemies[i].speed = rand() % 5 + 1;
    }
    g->player.pos.x = g->width / 2;
    g->player.pos.y = g->height - 50;
    g->player.dir = 0;
    g->player.speed = 5;
    g->player.shots = 0;
    g->score = 0;
}

void update_game(game *g) {
    for (int i = 0; i < g->num_enemies; i++) {
        g->enemies[i].pos.x += g->enemies[i].dir * g->enemies[i].speed;
        if (g->enemies[i].pos.x < 0 || g->enemies[i].pos.x > g->width) {
            g->enemies[i].dir *= -1;
        }
        if (g->enemies[i].pos.y > g->height) {
            g->enemies[i].pos.y = 0;
        }
        if (g->enemies[i].pos.y < 0) {
            g->enemies[i].pos.y = g->height;
        }
        if (g->enemies[i].pos.x > g->player.pos.x - 20 &&
            g->enemies[i].pos.x < g->player.pos.x + 20 &&
            g->enemies[i].pos.y > g->player.pos.y - 20 &&
            g->enemies[i].pos.y < g->player.pos.y + 20) {
            g->score += 100;
            g->enemies[i].pos.x = rand() % g->width;
            g->enemies[i].pos.y = rand() % g->height;
        }
    }
    g->player.pos.x += g->player.dir * g->player.speed;
    if (g->player.pos.x < 0) {
        g->player.pos.x = 0;
    }
    if (g->player.pos.x > g->width) {
        g->player.pos.x = g->width;
    }
    if (g->player.pos.y < 0) {
        g->player.pos.y = 0;
    }
    if (g->player.pos.y > g->height) {
        g->player.pos.y = g->height;
    }
    if (g->player.shots > 0) {
        g->player.shots--;
    }
}

void draw_game(game *g) {
    for (int i = 0; i < g->num_enemies; i++) {
        printf("E(%d, %d)\n", g->enemies[i].pos.x, g->enemies[i].pos.y);
    }
    printf("P(%d, %d)\n", g->player.pos.x, g->player.pos.y);
    printf("Score: %d\n", g->score);
}

int main() {
    game g;
    init_game(&g);
    while (1) {
        update_game(&g);
        draw_game(&g);
    }
    return 0;
}