//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CONSPIRACIES 100
#define MAX_CONSPIRACY_LENGTH 50
#define MAX_WORD_LENGTH 15

typedef struct {
    char *name;
    char *description;
} Conspiracy;

Conspiracy conspiracies[NUM_CONSPIRACIES];

void generate_conspiracy(int index) {
    char *noun1 = "government";
    char *noun2 = "aliens";
    char *verb1 = "controls";
    char *verb2 = "manipulates";
    char *adjective1 = "secret";
    char *adjective2 = "sinister";

    conspiracies[index].name = malloc(MAX_CONSPIRACY_LENGTH * sizeof(char));
    conspiracies[index].description = malloc(MAX_CONSPIRACY_LENGTH * sizeof(char));

    sprintf(conspiracies[index].name, "%s %s %s %s", noun1, verb1, noun2, adjective1);
    sprintf(conspiracies[index].description, "%s %s %s %s to %s %s %s %s.", noun1, verb2, adjective2, noun2, noun2, verb1, adjective1, noun1);
}

void generate_random_conspiracies() {
    srand(time(0));

    for (int i = 0; i < NUM_CONSPIRACIES; i++) {
        generate_conspiracy(i);
    }
}

void print_conspiracies() {
    for (int i = 0; i < NUM_CONSPIRACIES; i++) {
        printf("Conspiracy #%d:\nName: %s\nDescription: %s\n\n", i+1, conspiracies[i].name, conspiracies[i].description);
    }
}

int main() {
    generate_random_conspiracies();
    print_conspiracies();

    return 0;
}