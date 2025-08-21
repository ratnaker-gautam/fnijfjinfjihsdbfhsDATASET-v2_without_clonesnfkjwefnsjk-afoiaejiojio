//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory conspiracies[MAX_CONSPIRACIES];

void generate_conspiracies() {
    int i;

    srand(time(NULL));

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i].name = (char *) malloc(20 * sizeof(char));
        conspiracies[i].description = (char *) malloc(100 * sizeof(char));

        sprintf(conspiracies[i].name, "Conspiracy %d", i + 1);
        sprintf(conspiracies[i].description, "A secretive group of %s is controlling the world behind the scenes.",
                (rand() % 2)? "aliens" : "illuminati");
    }
}

void print_conspiracy(int index) {
    printf("Name: %s\n", conspiracies[index].name);
    printf("Description: %s\n", conspiracies[index].description);
}

int main() {
    int choice;

    generate_conspiracies();

    while (1) {
        printf("Random Conspiracy Theory Generator\n");
        printf("===============================\n");
        printf("1. Generate a new conspiracy theory\n");
        printf("2. Print a random conspiracy theory\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                generate_conspiracies();
                break;
            case 2:
                printf("Enter the index of the conspiracy theory (1-%d): ", MAX_CONSPIRACIES - 1);
                scanf("%d", &choice);
                if (choice >= 1 && choice <= MAX_CONSPIRACIES - 1) {
                    print_conspiracy(choice - 1);
                } else {
                    printf("Invalid index.\n");
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}