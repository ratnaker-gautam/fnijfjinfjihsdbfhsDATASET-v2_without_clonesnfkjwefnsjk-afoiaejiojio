//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
    char category[20];
};

void shuffle_elements(struct element elements[]) {
    int i, j, temp;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        for (j = i + 1; j < MAX_ELEMENTS; j++) {
            temp = rand() % 2;
            if (temp == 0) {
                struct element temp_element = elements[i];
                elements[i] = elements[j];
                elements[j] = temp_element;
            }
        }
    }
}

int main() {
    struct element elements[MAX_ELEMENTS];
    int i, j, score = 0;
    char choice;

    srand(time(NULL));
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = 'A' + (i % 26);
        elements[i].symbol[1] = 'A' + ((i / 26) % 26);
        elements[i].symbol[2] = '\0';
        elements[i].atomic_number = i + 1;
        if (i < 18) {
            strcpy(elements[i].category, "Nonmetal");
        } else if (i < 36) {
            strcpy(elements[i].category, "Metalloid");
        } else if (i < 86) {
            strcpy(elements[i].category, "Metal");
        } else if (i < 118) {
            strcpy(elements[i].category, "Nonmetal");
        } else {
            strcpy(elements[i].category, "Noble Gas");
        }
    }

    shuffle_elements(elements);

    for (i = 0; i < 10; i++) {
        printf("Question %d:\n", i + 1);
        for (j = 0; j < MAX_ELEMENTS; j++) {
            if (elements[j].atomic_number == (rand() % MAX_ELEMENTS) + 1) {
                printf("What is the symbol for element %d? ", elements[j].atomic_number);
                scanf(" %c", &choice);
                if (choice == elements[j].symbol[0] || choice == elements[j].symbol[1] || choice == elements[j].symbol[2]) {
                    score++;
                }
            }
        }
    }

    printf("Your final score is %d out of 10.\n", score);

    return 0;
}