//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_OBJ 10

typedef struct {
    char symbol;
    int x, y;
} Entity;

void initCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

void drawCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void addEntity(char canvas[HEIGHT][WIDTH], Entity *entity) {
    if (entity->x >= 0 && entity->x < WIDTH && entity->y >= 0 && entity->y < HEIGHT) {
        canvas[entity->y][entity->x] = entity->symbol;
    }
}

void moveEntity(Entity *entity, int dx, int dy) {
    entity->x += dx;
    entity->y += dy;
}

void randomPosition(Entity *entity) {
    entity->x = rand() % WIDTH;
    entity->y = rand() % HEIGHT;
}

void generateEntities(Entity entities[MAX_OBJ], int count) {
    const char symbols[] = {'#', '@', '&', '%', '$', '*', '!', '?', '+', '^'};
    for (int i = 0; i < count; i++) {
        entities[i].symbol = symbols[rand() % (sizeof(symbols) / sizeof(symbols[0]))];
        randomPosition(&entities[i]);
    }
}

void surrealMovement(Entity *entity) {
    int step = rand() % 3 - 1;  // Step can be -1, 0, or 1
    moveEntity(entity, step, step); // Diagonal movement

    // Wrap around the edges of the canvas
    if (entity->x < 0) entity->x = WIDTH - 1;
    if (entity->x >= WIDTH) entity->x = 0;
    if (entity->y < 0) entity->y = HEIGHT - 1;
    if (entity->y >= HEIGHT) entity->y = 0;
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char canvas[HEIGHT][WIDTH];
    Entity entities[MAX_OBJ];

    // Initialize entities
    generateEntities(entities, MAX_OBJ);

    while (1) {
        clearCanvas(canvas);
        
        // Move and add entities to the canvas
        for (int i = 0; i < MAX_OBJ; i++) {
            surrealMovement(&entities[i]);
            addEntity(canvas, &entities[i]);
        }

        // Draw the canvas
        drawCanvas(canvas);
        usleep(100000); // Sleep for 100 milliseconds
        printf("\033[%dA", HEIGHT);  // Move cursor up to re-draw canvas
    }

    return 0;
}