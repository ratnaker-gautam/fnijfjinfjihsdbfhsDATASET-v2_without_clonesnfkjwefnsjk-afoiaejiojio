//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10
#define NUM_OBJECTS 10
#define NUM_ENEMIES 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    char name[20];
    int health;
} Character;

typedef struct {
    char name[20];
    int attack;
} Enemy;

typedef struct {
    char name[20];
} Object;

void generate_room(int room_num) {
    printf("Room %d:\n", room_num);
}

void generate_object(int obj_num) {
    Object obj;
    obj.name[0] = '\0';
    printf("Object %d: %s\n", obj_num, obj.name);
}

void generate_enemy(int enemy_num) {
    Enemy enemy;
    enemy.name[0] = '\0';
    enemy.attack = rand() % 10 + 1;
    printf("Enemy %d: %s (Attack: %d)\n", enemy_num, enemy.name, enemy.attack);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROOMS; i++) {
        generate_room(i);
    }

    for (int i = 0; i < NUM_OBJECTS; i++) {
        generate_object(i);
    }

    for (int i = 0; i < NUM_ENEMIES; i++) {
        generate_enemy(i);
    }

    return 0;
}