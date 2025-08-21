//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_WORDS 100

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory theories[MAX_WORDS];

void generateTheory() {
    int n = rand() % MAX_WORDS;
    char *name = theories[n].name;
    char *description = theories[n].description;
    printf("New Conspiracy Theory: %s\n", name);
    printf("Description: %s\n", description);
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        theories[i].name = (char *) malloc(MAX_LENGTH * sizeof(char));
        theories[i].description = (char *) malloc(MAX_LENGTH * sizeof(char));

        sprintf(theories[i].name, "Conspiracy Theory #%d", i + 1);
        sprintf(theories[i].description, "A secretive group of %s is controlling the world behind the scenes.", rand() % 2? "aliens" : "illuminati");
    }

    int choice;
    while (1) {
        printf("Enter your choice:\n");
        printf("1. Generate a new conspiracy theory\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            generateTheory();
            break;

        case 2:
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}