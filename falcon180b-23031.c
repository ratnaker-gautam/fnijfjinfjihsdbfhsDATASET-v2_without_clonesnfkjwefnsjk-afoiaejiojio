//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 5

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int group;
    int period;
};

void initialize_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name = '\0';
        elements[i].atomic_number = 0;
        elements[i].group = 0;
        elements[i].period = 0;
    }
}

void read_elements_file(struct element elements[]) {
    FILE *file;
    char line[80];
    int i = 0;

    file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open elements file.\n");
        exit(1);
    }

    while (fgets(line, 80, file)!= NULL) {
        sscanf(line, "%s %c %d %d %d", elements[i].symbol, &elements[i].name, &elements[i].atomic_number, &elements[i].group, &elements[i].period);
        i++;
    }

    fclose(file);
}

int random_element(struct element elements[]) {
    return rand() % NUM_ELEMENTS;
}

int main() {
    struct element elements[NUM_ELEMENTS];
    int i, j, correct_answers = 0, attempts = 0, score = 0, user_score = 0;
    char answer[4];
    time_t start_time, end_time;

    initialize_elements(elements);
    read_elements_file(elements);

    srand(time(NULL));

    for (i = 0; i < NUM_ELEMENTS; i++) {
        do {
            j = random_element(elements);
        } while (j == i);

        printf("What is the symbol for element %d? ", j);
        scanf("%s", answer);

        if (strcmp(answer, elements[j].symbol) == 0) {
            correct_answers++;
        }

        if (attempts == MAX_ATTEMPTS) {
            printf("Time's up! The correct answer is %s.\n", elements[j].symbol);
        } else {
            printf("Incorrect. The correct answer is %s.\n", elements[j].symbol);
        }

        attempts++;
    }

    end_time = time(NULL);

    score = (float)correct_answers / NUM_ELEMENTS * 100;
    user_score = score;

    printf("\nYour final score is %.2f%%\n", score);

    return 0;
}