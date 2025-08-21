//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_THEORIES 1000
#define MAX_LENGTH 100
#define MAX_WORDS 50

struct theory {
    char name[MAX_LENGTH];
    char group[MAX_LENGTH];
    char motive[MAX_LENGTH];
};

void generate_theory(struct theory *t) {
    int i;
    for (i = 0; i < 3; i++) {
        int len = rand() % MAX_LENGTH + 1;
        t->name[i] = '\0';
        while (len-- > 0) {
            t->name[i] = rand() % 26 + 'A';
            i++;
        }
    }
}

int main() {
    srand(time(NULL));
    struct theory theories[MAX_THEORIES];
    int count = 0;

    while (count < MAX_THEORIES) {
        generate_theory(&theories[count]);
        if (strcmp(theories[count].name, "ILLUMINATI") == 0) {
            printf("Theory %d: The %s are controlled by the %s.\n", count + 1, theories[count].group, theories[count].motive);
        } else if (strcmp(theories[count].name, "LIZARD PEOPLE") == 0) {
            printf("Theory %d: The world is run by %s who can shape-shift into human form.\n", count + 1, theories[count].group);
        } else if (strcmp(theories[count].name, "FLAT EARTH") == 0) {
            printf("Theory %d: The Earth is actually flat, and all evidence to the contrary is a government conspiracy.\n", count + 1);
        } else if (strcmp(theories[count].name, "FAKE MOON LANDING") == 0) {
            printf("Theory %d: The moon landing was faked by the government to win the space race against the Soviets.\n", count + 1);
        } else if (strcmp(theories[count].name, "9/11 INSIDE JOB") == 0) {
            printf("Theory %d: The 9/11 attacks were an inside job orchestrated by the US government.\n", count + 1);
        } else {
            printf("Theory %d: %s\n", count + 1, theories[count].name);
        }
        count++;
    }

    return 0;
}