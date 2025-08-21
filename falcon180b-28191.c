//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_ROUNDS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int group;
    int period;
};

void init_elements(struct element elements[]) {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + i;
        elements[i].symbol[1] = '\0';
        elements[i].name = (i % 2)? 'a' : 'A';
        elements[i].atomic_number = i + 1;
        elements[i].group = i / 8;
        elements[i].period = i % 8;
    }
}

void shuffle_elements(struct element elements[]) {
    int i, j;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        j = rand() % NUM_ELEMENTS;
        struct element temp = elements[i];
        elements[i] = elements[j];
        elements[j] = temp;
    }
}

int compare_elements(const void *a, const void *b) {
    const struct element *e1 = a;
    const struct element *e2 = b;
    return strcmp(e1->symbol, e2->symbol);
}

void print_elements(const struct element elements[], int num_elements) {
    int i;
    for (i = 0; i < num_elements; i++) {
        printf("%-3s %-2c %d\n", elements[i].symbol, elements[i].name, elements[i].atomic_number);
    }
}

int main() {
    srand(time(NULL));

    struct element elements[NUM_ELEMENTS];
    init_elements(elements);
    shuffle_elements(elements);

    int num_rounds;
    printf("How many rounds do you want to play? ");
    scanf("%d", &num_rounds);

    int score = 0;
    int max_score = 0;
    int current_round = 1;

    while (current_round <= num_rounds) {
        int num_correct = 0;
        int num_elements = NUM_ELEMENTS;

        if (current_round == num_rounds) {
            num_elements = rand() % NUM_ELEMENTS + 1;
        }

        qsort(elements, num_elements, sizeof(struct element), compare_elements);

        printf("Round %d:\n", current_round);
        print_elements(elements, num_elements);

        char input[4];
        int i;
        for (i = 0; i < num_elements; i++) {
            printf("Enter the symbol for element %d: ", i + 1);
            scanf("%3s", input);
            if (strcmp(input, elements[i].symbol) == 0) {
                num_correct++;
            }
        }

        if (num_correct > max_score) {
            max_score = num_correct;
        }

        score += num_correct;
        current_round++;
    }

    printf("Your final score is %d out of %d.\n", score, num_rounds * NUM_ELEMENTS);

    return 0;
}