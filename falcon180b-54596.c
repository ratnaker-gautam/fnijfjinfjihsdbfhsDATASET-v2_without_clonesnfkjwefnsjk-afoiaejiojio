//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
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
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i].name = malloc(20);
        conspiracies[i].description = malloc(200);

        sprintf(conspiracies[i].name, "Conspiracy %d", i + 1);
        sprintf(conspiracies[i].description, "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed ac libero vitae lectus malesuada bibendum. Curabitur id elit vel est eleifend tincidunt. Sed vel velit sit amet augue bibendum bibendum. Donec eleifend, libero ac eleifend eleifend, quam turpis bibendum nisi, sit amet cursus enim massa nec velit. Nulla facilisi. Praesent velit nibh, bibendum vel elit nec, eleifend bibendum elit. Fusce velit nunc, euismod vel velit vitae, posuere rutrum velit. Sed velit nibh, bibendum vel elit nec, eleifend bibendum elit. Fusce velit nunc, euismod vel velit vitae, posuere rutrum velit. Sed velit nibh, bibendum vel elit nec, eleifend bibendum elit. Fusce velit nunc, euismod vel velit vitae, posuere rutrum velit.");
    }
}

void print_conspiracy(int index) {
    printf("Name: %s\n", conspiracies[index].name);
    printf("Description: %s\n", conspiracies[index].description);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    generate_conspiracies();

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Print a random conspiracy theory\n");
        printf("2. Print all conspiracy theories\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int index = rand() % MAX_CONSPIRACIES;
                print_conspiracy(index);
                break;
            case 2:
                printf("All Conspiracy Theories:\n");
                int i;
                for (i = 0; i < MAX_CONSPIRACIES; i++) {
                    print_conspiracy(i);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}