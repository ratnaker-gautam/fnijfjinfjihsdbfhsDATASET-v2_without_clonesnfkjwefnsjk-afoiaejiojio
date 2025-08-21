//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LENGTH 20
#define MAX_SYMBOL_LENGTH 3

struct Element {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
    char group[MAX_NAME_LENGTH];
    int period;
};

void read_elements(struct Element elements[], int count) {
    FILE *file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error opening elements.txt\n");
        exit(1);
    }

    int i = 0;
    while (fscanf(file, "%s %s %d %s %d", elements[i].name, elements[i].symbol, &elements[i].atomic_number, elements[i].group, &elements[i].period) == 5) {
        i++;
        if (i >= count) {
            break;
        }
    }

    fclose(file);
}

int main() {
    struct Element elements[MAX_ELEMENTS];
    int count = 0;

    read_elements(elements, MAX_ELEMENTS);
    count = MAX_ELEMENTS;

    int choice;
    do {
        printf("1. Quiz\n2. Display Elements\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int correct = 0;
                int total = 0;
                int index;
                do {
                    index = rand() % count;
                    printf("What is the name of the element with symbol %s?\n", elements[index].symbol);
                    char name[MAX_NAME_LENGTH];
                    scanf("%s", name);
                    if (strcmp(name, elements[index].name) == 0) {
                        correct++;
                    }
                    total++;
                } while (total < 10 && correct < 10);
                printf("You got %d out of 10 correct.\n", correct);
                break;

            case 2:
                for (int i = 0; i < count; i++) {
                    printf("%d. %s (%s) - Group: %s - Period: %d\n", i + 1, elements[i].name, elements[i].symbol, elements[i].group, elements[i].period);
                }
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}