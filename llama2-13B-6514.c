//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_SURVIVORS 10
#define MIN_HEALTH 100
#define MAX_HEALTH 200
#define ATTACK_RATE 50
#define DEFEND_RATE 75

struct survivor {
    int id;
    int health;
};

int main() {
    srand(time(NULL));

    // Initialize game state
    int num_survivors = 0;
    struct survivor survivors[MAX_SURVIVORS];

    // Generate random starting health for each survivor
    for (int i = 0; i < MAX_SURVIVORS; i++) {
        survivors[i].id = i;
        survivors[i].health = rand() % (MIN_HEALTH + 1) + MIN_HEALTH;
        num_survivors++;
    }

    // Print starting survivors
    printf("Survivors: \n");
    for (int i = 0; i < num_survivors; i++) {
        printf("[%d] Health: %d\n", survivors[i].id, survivors[i].health);
    }

    // Game loop
    while (num_survivors > 0) {
        // Print current state
        printf("Current State: \n");
        for (int i = 0; i < num_survivors; i++) {
            printf("[%d] Health: %d\n", survivors[i].id, survivors[i].health);
        }

        // Determine attacker and attack damage
        int attacker = rand() % num_survivors;
        int attack_damage = rand() % (ATTACK_RATE + 1) + 1;

        // Attack survivor
        survivors[attacker].health -= attack_damage;

        // Check for survivor death
        if (survivors[attacker].health <= 0) {
            num_survivors--;
            survivors[attacker].health = 0;
        }

        // Check for game over
        if (num_survivors == 0) {
            break;
        }

        // Defend against attacks
        for (int i = 0; i < num_survivors; i++) {
            if (i != attacker) {
                survivors[i].health += DEFEND_RATE * (survivors[attacker].health - MIN_HEALTH);
            }
        }
    }

    // Print final state
    printf("Final State: \n");
    for (int i = 0; i < num_survivors; i++) {
        printf("[%d] Health: %d\n", survivors[i].id, survivors[i].health);
    }

    return 0;
}