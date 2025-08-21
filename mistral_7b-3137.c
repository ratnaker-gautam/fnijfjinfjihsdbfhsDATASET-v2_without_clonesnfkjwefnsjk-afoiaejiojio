//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CONSPIRACIES 10
#define CONSPIRACY_LENGTH 100

typedef struct {
    char name[50];
    char theory[CONSPIRACY_LENGTH];
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACIES];

void generate_conspiracy(Conspiracy *conspiracy);
void print_conspiracy(Conspiracy conspiracy);

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(&conspiracies[i]);
    }

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        printf("\n\n########## CONSPIRACY THEORY %d ###########\n", i + 1);
        print_conspiracy(conspiracies[i]);
    }

    return 0;
}

void generate_conspiracy(Conspiracy *conspiracy) {
    strcpy(conspiracy->name, "The Illuminati");

    char theory[CONSPIRACY_LENGTH];

    strcpy(theory, "It is believed that ");
    strcat(theory, conspiracies[rand() % MAX_CONSPIRACIES].name);
    strcat(theory, " has been manipulating world events since the dawn of time. They control all major governments and corporations, and ");

    int secret_society = rand() % 3;

    switch (secret_society) {
        case 0:
            strcat(theory, "have hidden cities beneath the earth's surface, from which they plot their evil schemes.\n");
            break;
        case 1:
            strcat(theory, "are able to shape-shift into animals and humans, allowing them to infiltrate societies undetected.\n");
            break;
        case 2:
            strcat(theory, "have mastered the art of time travel, and use this power to manipulate historical events to their advantage.\n");
            break;
    }

    strcat(theory, "Their ultimate goal is to create a New World Order, where they rule over all humanity. But a small group of brave individuals, known as Truth Seekers, are determined to expose the truth and bring down this sinister organization.\n");

    strcpy(conspiracy->theory, theory);
}

void print_conspiracy(Conspiracy conspiracy) {
    printf("Name: %s\n", conspiracy.name);
    printf("Theory:\n%s\n", conspiracy.theory);
}