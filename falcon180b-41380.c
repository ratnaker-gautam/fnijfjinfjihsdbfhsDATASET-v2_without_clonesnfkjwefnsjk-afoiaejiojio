//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACIES 100
#define MAX_LENGTH 100

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];
int numConspiracies = 0;

void generateConspiracy() {
    char *noun1 = "government";
    char *noun2 = "aliens";
    char *verb = "controls";
    char *adjective1 = "secret";
    char *adjective2 = "ancient";
    char *preposition = "with";
    char *article = "the";

    char name[MAX_LENGTH];
    char description[MAX_LENGTH];

    sprintf(name, "%s %s %s %s %s %s", article, noun1, preposition, noun2, verb, adjective1);
    sprintf(description, "%s %s %s %s %s %s %s.", article, noun1, preposition, noun2, verb, adjective1, adjective2);

    conspiracies[numConspiracies] = (ConspiracyTheory) {
       .name = strdup(name),
       .description = strdup(description)
    };

    numConspiracies++;
}

void printConspiracy(int index) {
    printf("Name: %s\n", conspiracies[index].name);
    printf("Description: %s\n", conspiracies[index].description);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generateConspiracy();
    }

    int choice;
    do {
        printf("Enter a number to view a conspiracy theory or 0 to exit: ");
        scanf("%d", &choice);

        if (choice >= 0 && choice < numConspiracies) {
            printConspiracy(choice);
        }
    } while (choice!= 0);

    return 0;
}