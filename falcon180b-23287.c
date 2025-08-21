//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_CONSPIRACY_LENGTH 100

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];

void generate_conspiracy_theories() {
    int i;
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i].name = malloc(MAX_CONSPIRACY_LENGTH * sizeof(char));
        conspiracies[i].description = malloc(MAX_CONSPIRACY_LENGTH * sizeof(char));
        sprintf(conspiracies[i].name, "Conspiracy Theory %d", i + 1);
        sprintf(conspiracies[i].description, "The government is hiding the truth about %s.", conspiracies[i].name);
    }
}

void print_conspiracy_theory(int index) {
    printf("Name: %s\n", conspiracies[index].name);
    printf("Description: %s\n", conspiracies[index].description);
}

int main() {
    srand(time(NULL));

    generate_conspiracy_theories();

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Print a random conspiracy theory\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int index = rand() % MAX_CONSPIRACIES;
                print_conspiracy_theory(index);
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 2);

    return 0;
}