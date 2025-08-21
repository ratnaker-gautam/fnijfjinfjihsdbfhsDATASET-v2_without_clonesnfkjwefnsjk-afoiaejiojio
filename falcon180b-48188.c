//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 100
#define NUM_ATTACKS 10

struct alien {
    int id;
    int strength;
    int health;
};

void generate_aliens(struct alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].id = i + 1;
        aliens[i].strength = rand() % 100 + 1;
        aliens[i].health = rand() % 100 + 1;
    }
}

void print_aliens(struct alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        printf("Alien %d: Strength %d, Health %d\n", aliens[i].id, aliens[i].strength, aliens[i].health);
    }
}

int calculate_attack_damage(int strength) {
    return rand() % strength + 1;
}

void simulate_attack(struct alien attacker, struct alien defender) {
    int damage = calculate_attack_damage(attacker.strength);
    defender.health -= damage;

    if (defender.health <= 0) {
        printf("Alien %d has been defeated!\n", defender.id);
    } else {
        printf("Alien %d has %d health left.\n", defender.id, defender.health);
    }
}

int main() {
    srand(time(NULL));

    struct alien aliens[NUM_ALIENS];
    generate_aliens(aliens);
    print_aliens(aliens);

    int invasion_success = 0;

    for (int i = 0; i < NUM_ATTACKS; i++) {
        int attacker_id = rand() % NUM_ALIENS;
        int defender_id = rand() % NUM_ALIENS;

        while (defender_id == attacker_id) {
            defender_id = rand() % NUM_ALIENS;
        }

        struct alien attacker = aliens[attacker_id];
        struct alien defender = aliens[defender_id];

        simulate_attack(attacker, defender);

        if (defender.health <= 0) {
            invasion_success++;
        }
    }

    printf("Invasion success rate: %.2f%%\n", (float)invasion_success / NUM_ATTACKS * 100);

    return 0;
}