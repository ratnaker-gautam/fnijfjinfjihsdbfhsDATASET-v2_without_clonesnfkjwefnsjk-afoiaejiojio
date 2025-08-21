//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} coord;

typedef struct {
    char type;
    int hp;
    coord pos;
} entity;

char map[100][100];
entity entities[100];
int num_entities = 0;

void generate_map() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (rand() % 10 == 0) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }
}

void generate_entities() {
    for (int i = 0; i < 100; i++) {
        if (rand() % 10 == 0) {
            entity e = { 'P', 100, { rand() % 100, rand() % 100 } };
            entities[num_entities++] = e;
        }
    }
}

void print_map() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void print_entities() {
    for (int i = 0; i < num_entities; i++) {
        printf("%c: (%d, %d)\n", entities[i].type, entities[i].pos.x, entities[i].pos.y);
    }
}

int main() {
    srand(time(NULL));
    generate_map();
    generate_entities();
    print_map();
    print_entities();
    return 0;
}