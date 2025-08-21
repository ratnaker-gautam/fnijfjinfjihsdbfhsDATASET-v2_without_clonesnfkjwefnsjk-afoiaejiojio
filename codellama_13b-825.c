//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
    int health;
    int attack;
    int defense;
} Entity;

void init_map(Entity entities[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            entities[i][j].x = j;
            entities[i][j].y = i;
            entities[i][j].health = rand() % 10 + 1;
            entities[i][j].attack = rand() % 10 + 1;
            entities[i][j].defense = rand() % 10 + 1;
        }
    }
}

void print_map(Entity entities[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", entities[i][j].health);
        }
        printf("\n");
    }
}

void move_entity(Entity entities[HEIGHT][WIDTH], int x, int y, int dx, int dy) {
    if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT) {
        entities[y][x].x = entities[y + dy][x + dx].x;
        entities[y][x].y = entities[y + dy][x + dx].y;
    }
}

void attack_entity(Entity entities[HEIGHT][WIDTH], int x, int y, int dx, int dy) {
    if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT) {
        entities[y][x].health -= entities[y + dy][x + dx].attack;
    }
}

void defend_entity(Entity entities[HEIGHT][WIDTH], int x, int y, int dx, int dy) {
    if (x + dx >= 0 && x + dx < WIDTH && y + dy >= 0 && y + dy < HEIGHT) {
        entities[y][x].health -= entities[y + dy][x + dx].defense;
    }
}

int main() {
    Entity entities[HEIGHT][WIDTH];
    init_map(entities);
    print_map(entities);

    int player_x = 0;
    int player_y = 0;

    while (1) {
        printf("Enter a command: ");
        char command[10];
        scanf("%s", command);

        if (strcmp(command, "move") == 0) {
            int dx, dy;
            scanf("%d %d", &dx, &dy);
            move_entity(entities, player_x, player_y, dx, dy);
        } else if (strcmp(command, "attack") == 0) {
            int dx, dy;
            scanf("%d %d", &dx, &dy);
            attack_entity(entities, player_x, player_y, dx, dy);
        } else if (strcmp(command, "defend") == 0) {
            int dx, dy;
            scanf("%d %d", &dx, &dy);
            defend_entity(entities, player_x, player_y, dx, dy);
        }

        print_map(entities);
    }

    return 0;
}