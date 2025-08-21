//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ALIENS 100
#define MAX_UFO_SIGHTINGS 10

typedef struct {
    int x, y;
} Coord;

typedef struct {
    Coord position;
    int size;
} Ufo;

typedef struct {
    int count;
    Ufo ufos[MAX_ALIENS];
} AlienInvasion;

AlienInvasion ai;

void print_message(const char* message) {
    printf("%s\n", message);
}

void print_ufos() {
    printf("UFOs positions:\n");
    for (int i = 0; i < ai.count; ++i) {
        printf("UFO %d at (%d, %d) with size %d\n", i + 1, ai.ufos[i].position.x, ai.ufos[i].position.y, ai.ufos[i].size);
    }
}

void calculate_probability() {
    int ufo_sightings = 0;
    int total_aliens = 0;

    for (int i = 0; i < ai.count; ++i) {
        total_aliens += ai.ufos[i].size;
        if (ai.ufos[i].size > 10) {
            ++ufo_sightings;
        }
    }

    float probability = (float) ufo_sightings / total_aliens;
    printf("Alien Invasion Probability: %.2f%%\n", probability * 100);
}

void generate_ufos() {
    for (int i = 0; i < ai.count; ++i) {
        ai.ufos[i].position.x = rand() % 100;
        ai.ufos[i].position.y = rand() % 100;
        ai.ufos[i].size = rand() % 20 + 1;
    }
}

int main() {
    srand(time(NULL));

    ai.count = 0;

    for (int i = 0; i < MAX_UFO_SIGHTINGS; ++i) {
        if (ai.count >= MAX_ALIENS) {
            print_message("Maximum number of UFOs reached. Exiting...");
            break;
        }

        generate_ufos();
        ai.count++;
    }

    print_message("UFOs detected:");
    print_ufos();
    calculate_probability();

    return 0;
}