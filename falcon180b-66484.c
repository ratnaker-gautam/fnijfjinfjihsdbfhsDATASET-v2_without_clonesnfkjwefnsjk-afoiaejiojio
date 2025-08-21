//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EXTRA_TERRESTRIALS 1000
#define MAX_DAYS 365
#define INVASION_THRESHOLD 100

struct alien {
    char name[20];
    int strength;
    int days_since_last_invasion;
};

struct alien aliens[MAX_EXTRA_TERRESTRIALS];
int num_aliens = 0;

void init_aliens() {
    for (int i = 0; i < MAX_EXTRA_TERRESTRIALS; i++) {
        aliens[i].strength = rand() % 100 + 1;
        aliens[i].days_since_last_invasion = rand() % MAX_DAYS + 1;
    }
}

void print_aliens() {
    printf("Aliens:\n");
    for (int i = 0; i < num_aliens; i++) {
        printf("%s (%d strength) - Last invaded %d days ago\n", aliens[i].name, aliens[i].strength, aliens[i].days_since_last_invasion);
    }
}

void simulate_day() {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].days_since_last_invasion++;
        if (aliens[i].days_since_last_invasion >= MAX_DAYS) {
            aliens[i].strength += rand() % 10 + 1;
            aliens[i].days_since_last_invasion = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    init_aliens();

    int days_until_invasion = 0;
    while (days_until_invasion < MAX_DAYS) {
        printf("Day %d:\n", days_until_invasion + 1);
        print_aliens();
        simulate_day();
        days_until_invasion++;
    }

    int invasion_strength = 0;
    for (int i = 0; i < num_aliens; i++) {
        invasion_strength += aliens[i].strength;
    }

    if (invasion_strength >= INVASION_THRESHOLD) {
        printf("The aliens have invaded Earth with a combined strength of %d!\n", invasion_strength);
    } else {
        printf("The aliens have not invaded Earth.\n");
    }

    return 0;
}