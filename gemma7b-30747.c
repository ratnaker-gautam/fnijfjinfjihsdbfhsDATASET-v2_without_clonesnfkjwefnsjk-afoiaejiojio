//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
    char name[20];
    int room;
    int health;
    int attack;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
    {"Mr. Jones", 1, 100, 15},
    {"Ms. Smith", 2, 80, 12},
    {"Mr. Brown", 3, 60, 10},
    {"Mrs. White", 4, 40, 8},
    {"Mr. Green", 5, 20, 6}
};

void move_ghost(Ghost *ghost) {
    int direction = rand() % 4;
    switch (direction) {
        case 0:
            ghost->room++;
            break;
        case 1:
            ghost->room--;
            break;
        case 2:
            ghost->room += 2;
            break;
        case 3:
            ghost->room -= 2;
            break;
    }
}

void attack_ghost(Ghost *ghost) {
    int damage = rand() % ghost->attack;
    ghost->health -= damage;
    if (ghost->health <= 0) {
        printf("Ghost %s has been defeated!\n", ghost->name);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_GHOSTS; i++) {
        move_ghost(&ghosts[i]);
        attack_ghost(&ghosts[i]);
    }

    return 0;
}