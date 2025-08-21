//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];

void generate_theories() {
    int i;
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i].name = malloc(30 * sizeof(char));
        conspiracies[i].description = malloc(200 * sizeof(char));

        sprintf(conspiracies[i].name, "Theory %d", i + 1);
        sprintf(conspiracies[i].description, "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed ac libero eu ante lobortis eleifend. ");
    }
}

int main() {
    srand(time(NULL));
    generate_theories();

    int choice;

    while (1) {
        printf("Enter your choice:\n");
        printf("1. Generate a new conspiracy theory\n");
        printf("2. Print all conspiracy theories\n");
        printf("3. Exit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                generate_theories();
                break;
            case 2:
                printf("Conspiracy theories:\n");
                for (int i = 0; i < MAX_CONSPIRACIES; i++) {
                    printf("%s: %s\n", conspiracies[i].name, conspiracies[i].description);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}