//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RAD_TO_DEG 57.2957795130823208768421113

struct Survivor {
    int health;
    int food;
    int water;
};

void calculate_survivor_needs(struct Survivor* survivor, int temperature) {
    int base_metabolism = 10;
    int metabolism_increase = (temperature > 37) ? (temperature - 37) : 0;

    survivor->food += base_metabolism + metabolism_increase;
    survivor->water += base_metabolism * 0.3;

    if (survivor->health < 0) {
        survivor->food = 0;
        survivor->water = 0;
    }
}

void update_survivor_stats(struct Survivor* survivor) {
    survivor->health -= survivor->food * 0.2;
    survivor->food -= survivor->water * 0.1;
}

void print_survivor_stats(const struct Survivor* survivor) {
    printf("Survivor stats:\n");
    printf("Health: %d\n", survivor->health);
    printf("Food: %d\n", survivor->food);
    printf("Water: %d\n", survivor->water);
}

int main() {
    srand(time(NULL));

    struct Survivor survivor = { .health = 100, .food = 10, .water = 10 };
    int temperature = rand() % 100;

    for (int day = 1; day <= 30; day++) {
        calculate_survivor_needs(&survivor, temperature);
        update_survivor_stats(&survivor);
        print_survivor_stats(&survivor);

        temperature = rand() % 101;

        if (survivor.health <= 0) {
            printf("Day %d: Survivor has died. Game over.\n", day);
            break;
        }
    }

    return 0;
}