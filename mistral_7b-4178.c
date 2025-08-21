//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 12
#define TABLE_SIZE (ROWS * COLS)
#define QUESTIONS 10

typedef struct {
    char symbol;
    char name[20];
    int group;
    int atomic_number;
} Element;

Element elements[TABLE_SIZE];

void generate_table() {
    int i, j;
    for (i = 0; i < TABLE_SIZE; i++) {
        elements[i].symbol = 'A' + i / COLS;
        elements[i].name[0] = elements[i].symbol;
        for (j = 1; j < 20; j++) {
            elements[i].name[j] = ' ';
        }
        elements[i].group = i / COLS + 1;
        elements[i].atomic_number = i + 1;
    }
}

void print_table() {
    int i, j;
    printf("+--------+-----------------------------------+-----------------+");
    printf("\n| %2s | %-20s | Group | Atomic Number |\n", "Symbol", "Name");
    printf("+--------+-----------------------------------+-----------------+\n");
    for (i = 0; i < TABLE_SIZE; i++) {
        printf("| %-3c | %-20s | %-5d | %-13d |\n", elements[i].symbol, elements[i].name, elements[i].group, elements[i].atomic_number);
    }
    printf("+--------+-----------------------------------+-----------------+\n");
}

void ask_question() {
    int i, answer, random_index;
    char question[50];

    srand(time(NULL));
    random_index = rand() % TABLE_SIZE;

    sprintf(question, "Which element is represented by the symbol '%c' and belongs to group %d?", elements[random_index].symbol, elements[random_index].group);
    printf("%s\n", question);
    scanf("%d", &answer);

    if (answer == elements[random_index].group) {
        printf("Correct!\n");
    } else {
        printf("Sorry, try again. The correct answer is %d.\n", elements[random_index].group);
    }
}

int main() {
    int i, score = 0;

    generate_table();
    print_table();

    for (i = 0; i < QUESTIONS; i++) {
        ask_question();
        score++;
    }

    printf("You scored %d out of %d.\n", score, QUESTIONS);

    return 0;
}