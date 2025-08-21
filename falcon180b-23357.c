//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_ATTEMPTS 10

struct element {
    char name[3];
    char symbol;
    int atomic_number;
    char category[10];
};

void generate_table(struct element elements[NUM_ELEMENTS]) {
    FILE *fp;
    fp = fopen("periodic_table.txt", "w");
    if (fp == NULL) {
        printf("Error creating file\n");
        exit(1);
    }
    fprintf(fp, "Periodic Table\n");
    fprintf(fp, "-------------\n");
    fprintf(fp, "Element\tSymbol\tAtomic Number\tCategory\n");
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        fprintf(fp, "%s\t%c\t%d\t%s\n", elements[i].name, elements[i].symbol, elements[i].atomic_number, elements[i].category);
    }
    fclose(fp);
}

int main() {
    srand(time(NULL));
    struct element elements[NUM_ELEMENTS];
    for (int i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].name[0] = 'A' + i;
        elements[i].name[1] = 'a';
        elements[i].name[2] = '\0';
        elements[i].symbol = 'A' + i;
        elements[i].atomic_number = i + 1;
        if (i < 18) {
            strcpy(elements[i].category, "Nonmetal");
        } else if (i < 36) {
            strcpy(elements[i].category, "Metal");
        } else if (i < 86) {
            strcpy(elements[i].category, "Metalloid");
        } else if (i < 118) {
            strcpy(elements[i].category, "Nonmetal");
        } else {
            strcpy(elements[i].category, "Noble Gas");
        }
    }

    int score = 0;
    int attempts = 0;
    char user_answer[10];
    char correct_answer[10];

    printf("Welcome to the Periodic Table Quiz!\n");

    while (score < NUM_ELEMENTS && attempts < MAX_ATTEMPTS) {
        int index = rand() % NUM_ELEMENTS;
        printf("Question %d:\n", score + 1);
        printf("What is the symbol for element %s?\n", elements[index].name);
        scanf("%s", user_answer);

        strcpy(correct_answer, elements[index].symbol);
        if (strcmp(user_answer, correct_answer) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The correct answer is %s.\n", correct_answer);
        }

        attempts++;
    }

    if (score == NUM_ELEMENTS) {
        printf("Congratulations! You got a perfect score!\n");
    } else {
        printf("Your final score is %d out of %d.\n", score, NUM_ELEMENTS);
    }

    return 0;
}