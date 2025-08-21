//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int food;
    int score;
} Pacman;

typedef struct {
    int x;
    int y;
} Food;

typedef struct {
    int x;
    int y;
} Ghost;

int main() {
    srand(time(0));
    
    int food_x = rand() % 20 + 1;
    int food_y = rand() % 20 + 1;
    
    int ghost_x[3] = {10, 14, 18};
    int ghost_y[3] = {11, 15, 19};
    
    int pacman_x = 8;
    int pacman_y = 8;
    
    int score = 0;
    
    Pacman pacman;
    Food food;
    Ghost ghost[3];
    
    pacman.x = pacman_x;
    pacman.y = pacman_y;
    pacman.width = 3;
    pacman.height = 3;
    pacman.food = food_x;
    pacman.score = score;
    
    food.x = food_x;
    food.y = food_y;
    
    ghost[0].x = ghost_x[0];
    ghost[0].y = ghost_y[0];
    ghost[1].x = ghost_x[1];
    ghost[1].y = ghost_y[1];
    ghost[2].x = ghost_x[2];
    ghost[2].y = ghost_y[2];
    
    while (1) {
        printf("Score: %d\n", pacman.score);
        printf("Food: (%d, %d)\n", food.x, food.y);
        printf("Ghosts:");
        for (int i = 0; i < 3; i++) {
            printf(" (%d, %d)", ghost[i].x, ghost[i].y);
        }
        printf("\n");
        
        if (pacman.x == food.x && pacman.y == food.y) {
            food.x = rand() % 20 + 1;
            food.y = rand() % 20 + 1;
            score++;
        }
        
        if (pacman.x >= pacman.width || pacman.x < 0 || pacman.y >= pacman.height || pacman.y < 0) {
            printf("Game over!\n");
            break;
        }
        
        if (pacman.x == ghost[0].x && pacman.y == ghost[0].y || pacman.x == ghost[1].x && pacman.y == ghost[1].y || pacman.x == ghost[2].x && pacman.y == ghost[2].y) {
            printf("Game over!\n");
            break;
        }
        
        pacman.x += 1;
        if (pacman.x == pacman.width + 1) {
            pacman.x = 0;
        }
        pacman.y += 1;
        if (pacman.y == pacman.height + 1) {
            pacman.y = 0;
        }
    }
    
    return 0;
}