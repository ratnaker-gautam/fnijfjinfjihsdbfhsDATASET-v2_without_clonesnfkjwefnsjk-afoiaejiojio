//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 1000
#define MAX_ALIENS 100
#define MIN_ALIEN_SIZE 1
#define MAX_ALIEN_SIZE 10
#define MIN_ALIEN_SPEED 1
#define MAX_ALIEN_SPEED 10
#define MIN_ALIEN_INTELLIGENCE 1
#define MAX_ALIEN_INTELLIGENCE 10
#define MIN_ALIEN_TECHNOLOGY 1
#define MAX_ALIEN_TECHNOLOGY 10
#define MIN_ALIEN_WEAPONRY 1
#define MAX_ALIEN_WEAPONRY 10
#define MIN_ALIEN_SHIELDING 1
#define MAX_ALIEN_SHIELDING 10

struct alien {
    int size;
    int speed;
    int intelligence;
    int technology;
    int weaponry;
    int shielding;
};

void generate_alien(struct alien *alien) {
    alien->size = rand() % (MAX_ALIEN_SIZE - MIN_ALIEN_SIZE + 1) + MIN_ALIEN_SIZE;
    alien->speed = rand() % (MAX_ALIEN_SPEED - MIN_ALIEN_SPEED + 1) + MIN_ALIEN_SPEED;
    alien->intelligence = rand() % (MAX_ALIEN_INTELLIGENCE - MIN_ALIEN_INTELLIGENCE + 1) + MIN_ALIEN_INTELLIGENCE;
    alien->technology = rand() % (MAX_ALIEN_TECHNOLOGY - MIN_ALIEN_TECHNOLOGY + 1) + MIN_ALIEN_TECHNOLOGY;
    alien->weaponry = rand() % (MAX_ALIEN_WEAPONRY - MIN_ALIEN_WEAPONRY + 1) + MIN_ALIEN_WEAPONRY;
    alien->shielding = rand() % (MAX_ALIEN_SHIELDING - MIN_ALIEN_SHIELDING + 1) + MIN_ALIEN_SHIELDING;
}

int main() {
    srand(time(NULL));

    int tries = 0;
    while (tries < MAX_TRIES) {
        struct alien alien;
        generate_alien(&alien);

        int total_score = 0;
        total_score += alien.size * 10;
        total_score += alien.speed * 10;
        total_score += alien.intelligence * 10;
        total_score += alien.technology * 10;
        total_score += alien.weaponry * 10;
        total_score += alien.shielding * 10;

        if (total_score > 0) {
            printf("Alien invasion probability: %d%%\n", total_score);
        } else {
            printf("No alien invasion detected.\n");
        }

        tries++;
    }

    return 0;
}