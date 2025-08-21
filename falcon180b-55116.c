//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_WORDS 1000
#define MAX_CONSPIRACIES 100

typedef struct {
    char *name;
    char *description;
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACIES];
int num_conspiracies = 0;

void generate_conspiracy() {
    char *noun1 = "government";
    char *noun2 = "aliens";
    char *noun3 = "corporation";
    char *noun4 = "secret society";
    char *verb1 = "control";
    char *verb2 = "manipulate";
    char *verb3 = "cover up";
    char *verb4 = "influence";
    char *adjective1 = "sinister";
    char *adjective2 = "shadowy";
    char *adjective3 = "malevolent";
    char *adjective4 = "nefarious";

    char name[MAX_LENGTH];
    char description[MAX_LENGTH];

    sprintf(name, "%s %s %s %s",
        noun1, noun2, noun3, noun4);

    sprintf(description, "%s %s %s %s by %s %s %s %s",
        verb1, verb2, verb3, verb4,
        adjective1, adjective2, adjective3, adjective4);

    conspiracies[num_conspiracies] = (Conspiracy) {
       .name = strdup(name),
       .description = strdup(description)
    };

    num_conspiracies++;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy();
    }

    int choice;
    do {
        printf("Enter a number to generate a random conspiracy theory:\n");
        for (int i = 0; i < num_conspiracies; i++) {
            printf("%d. %s\n", i + 1, conspiracies[i].name);
        }
        scanf("%d", &choice);
        printf("Conspiracy Theory #%d:\nName: %s\nDescription: %s\n",
            choice, conspiracies[choice - 1].name, conspiracies[choice - 1].description);
    } while (choice!= 0);

    return 0;
}