//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAP_WIDTH 50
#define MAP_HEIGHT 50
#define MAX_MONSTERS 20
#define MAX_ITEMS 30

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

Tile tiles[MAP_WIDTH][MAP_HEIGHT];

typedef struct {
    Point position;
    char symbol;
    int color;
} Entity;

Entity player;
Entity monsters[MAX_MONSTERS];
Entity items[MAX_ITEMS];

int num_monsters;
int num_items;

void generate_map(void) {
    srand(time(NULL));

    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            tiles[x][y].symbol = rand() % 10 + '0';
            tiles[x][y].color = rand() % 8 + 1;
        }
    }

    player.position.x = rand() % MAP_WIDTH;
    player.position.y = rand() % MAP_HEIGHT;
    player.symbol = '@';
    player.color = 7;

    num_monsters = rand() % (MAX_MONSTERS - 1) + 1;
    num_items = rand() % (MAX_ITEMS - 1) + 1;

    for (int i = 0; i < num_monsters; i++) {
        monsters[i].position.x = rand() % MAP_WIDTH;
        monsters[i].position.y = rand() % MAP_HEIGHT;
        monsters[i].symbol = 'M';
        monsters[i].color = 1;
    }

    for (int i = 0; i < num_items; i++) {
        items[i].position.x = rand() % MAP_WIDTH;
        items[i].position.y = rand() % MAP_HEIGHT;
        items[i].symbol = '$';
        items[i].color = 6;
    }
}

void draw_map(void) {
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            printf("%c", tiles[x][y].symbol);
        }
        printf("\n");
    }
}

void draw_entities(void) {
    printf("@");
}

void *generate_thread(void *arg) {
    generate_map();
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, generate_thread, NULL);

    while (1) {
        draw_map();
        draw_entities();
        usleep(100000);
    }

    return 0;
}