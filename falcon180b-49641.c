//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct Element {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
};

void init_elements(struct Element elements[]) {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].atomic_weight = 0;
    }
}

void load_elements(struct Element elements[]) {
    FILE *file;
    char line[80];
    int i = 0;

    file = fopen("elements.txt", "r");

    if (file == NULL) {
        printf("Error: could not open elements file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        sscanf(line, "%s%c%d%d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].atomic_weight);
        i++;
    }

    fclose(file);
}

int main() {
    struct Element elements[MAX_ELEMENTS];
    int i, j, k, score = 0;
    char input[5];
    time_t start_time, end_time;

    init_elements(elements);
    load_elements(elements);

    srand(time(NULL));
    k = rand() % MAX_ELEMENTS;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You have %d seconds to answer each question.\n\n", 5);

    start_time = time(NULL);

    while (score < 10) {
        i = rand() % MAX_ELEMENTS;

        while (i == k) {
            i = rand() % MAX_ELEMENTS;
        }

        printf("What is the symbol for element #%d? ", i + 1);
        scanf("%s", input);

        j = 0;
        while (j < 3 && input[j]!= '\0') {
            if (input[j]!= elements[i].symbol[j]) {
                break;
            }
            j++;
        }

        if (j == 3) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[i].symbol);
        }

        end_time = time(NULL);
        if (difftime(end_time, start_time) >= 10) {
            printf("Time's up! Your final score is %d out of 10.\n", score);
            break;
        }
    }

    return 0;
}