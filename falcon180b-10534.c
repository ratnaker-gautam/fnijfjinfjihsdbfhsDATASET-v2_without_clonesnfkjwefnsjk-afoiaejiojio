//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 5
#define TIMEOUT_SECONDS 10

struct element {
    char symbol[3];
    char name;
    int atomic_number;
    int group;
    int period;
    char category[20];
};

void shuffle_array(char arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n; i++) {
        j = rand() % n;
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void print_element(struct element e) {
    printf("Symbol: %s\n", e.symbol);
    printf("Name: %c\n", e.name);
    printf("Atomic Number: %d\n", e.atomic_number);
    printf("Group: %d\n", e.group);
    printf("Period: %d\n", e.period);
    printf("Category: %s\n\n", e.category);
}

int main() {
    struct element elements[NUM_ELEMENTS];
    char answer[3];
    int score = 0;
    int attempts = 0;
    int i, j, correct_index;
    int start_time, end_time, elapsed_time;

    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].symbol[0] = (char) (i + 65);
        elements[i].symbol[1] = (char) (i + 65);
        elements[i].symbol[2] = '\0';
        elements[i].name = (char) (i + 65);
        elements[i].atomic_number = i + 1;
        elements[i].group = i / 8 + 1;
        elements[i].period = i % 8 + 1;
        if (i < 18) {
            strcpy(elements[i].category, "Nonmetal");
        } else if (i < 36) {
            strcpy(elements[i].category, "Metalloid");
        } else if (i < 56) {
            strcpy(elements[i].category, "Metal");
        } else if (i < 86) {
            strcpy(elements[i].category, "Nonmetal");
        } else if (i < 118) {
            strcpy(elements[i].category, "Metalloid");
        }
    }

    srand(time(NULL));
    shuffle_array(elements, NUM_ELEMENTS);

    printf("Welcome to the Periodic Table Quiz!\n\n");

    start_time = time(NULL);

    for (i = 0; i < NUM_ELEMENTS; i++) {
        print_element(elements[i]);
        printf("Enter the symbol for this element: ");
        scanf("%s", answer);

        correct_index = -1;
        for (j = 0; j < NUM_ELEMENTS; j++) {
            if (strcmp(answer, elements[j].symbol) == 0) {
                correct_index = j;
                break;
            }
        }

        if (correct_index == -1) {
            printf("Incorrect!\n");
        } else {
            printf("Correct!\n");
            score++;
        }

        attempts++;
        if (attempts >= MAX_ATTEMPTS) {
            break;
        }
    }

    end_time = time(NULL);
    elapsed_time = end_time - start_time;

    printf("\nYour final score is: %d/%d\n", score, NUM_ELEMENTS);
    printf("Time taken: %d seconds\n", elapsed_time);

    return 0;
}