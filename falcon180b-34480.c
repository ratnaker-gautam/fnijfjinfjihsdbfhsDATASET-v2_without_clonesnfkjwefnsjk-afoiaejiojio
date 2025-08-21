//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_ATTACKS 1000

typedef struct {
    int x;
    int y;
    int z;
} Vector;

typedef struct {
    Vector position;
    int strength;
} Alien;

Alien aliens[MAX_ALIENS];
int num_aliens = 0;

int calculate_attack(Vector target) {
    int attack = 0;
    for (int i = 0; i < num_aliens; i++) {
        Vector diff = {target.x - aliens[i].position.x, target.y - aliens[i].position.y, target.z - aliens[i].position.z};
        attack += aliens[i].strength * sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    }
    return attack;
}

void spawn_alien(int strength) {
    if (num_aliens >= MAX_ALIENS) {
        printf("No more space for aliens!\n");
        return;
    }
    Alien alien = {0};
    alien.position.x = rand() % 1000;
    alien.position.y = rand() % 1000;
    alien.position.z = rand() % 1000;
    alien.strength = strength;
    aliens[num_aliens++] = alien;
    printf("Alien spawned at (%d, %d, %d) with strength %d\n", alien.position.x, alien.position.y, alien.position.z, alien.strength);
}

int main() {
    srand(time(NULL));
    int earth_strength = rand() % 100;
    printf("Earth's defense strength: %d\n", earth_strength);
    int num_attacks = 0;
    while (1) {
        Vector target = {rand() % 1000, rand() % 1000, rand() % 1000};
        int attack_strength = calculate_attack(target);
        if (attack_strength > earth_strength) {
            printf("Invasion successful!\n");
            return 0;
        }
        num_attacks++;
        if (num_attacks == MAX_ATTACKS) {
            printf("Invasion failed after %d attacks\n", num_attacks);
            return 0;
        }
        spawn_alien(rand() % 101);
    }
    return 0;
}