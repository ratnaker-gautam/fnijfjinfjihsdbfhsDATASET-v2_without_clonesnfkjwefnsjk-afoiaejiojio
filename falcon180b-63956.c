//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_ELEMENTS 118
#define MAX_QUESTIONS 10
#define MAX_LENGTH 100

struct {
    char name[MAX_LENGTH];
    char symbol[MAX_LENGTH];
    int atomic_number;
    int group;
    int period;
} elements[MAX_ELEMENTS] = {
    {"Hydrogen", "H", 1, 1, 1},
    {"Helium", "He", 2, 18, 1},
    {"Lithium", "Li", 3, 1, 2},
    {"Beryllium", "Be", 4, 2, 2},
    {"Boron", "B", 5, 13, 2},
    {"Carbon", "C", 6, 14, 2},
    {"Nitrogen", "N", 7, 15, 2},
    {"Oxygen", "O", 8, 16, 2},
    {"Fluorine", "F", 9, 17, 2},
    {"Neon", "Ne", 10, 18, 2}
};

struct {
    char question[MAX_LENGTH];
    int answer;
} questions[MAX_QUESTIONS];

void generate_question(int index) {
    int element_index = rand() % MAX_ELEMENTS;
    strcpy(questions[index].question, "What is the symbol of ");
    strcat(questions[index].question, elements[element_index].name);
    questions[index].answer = elements[element_index].symbol[0];
}

int is_correct(int index, char answer) {
    if (answer == questions[index].answer) {
        return 1;
    } else {
        return 0;
    }
}

void quiz() {
    int score = 0;
    srand(time(NULL));
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        generate_question(i);
        char answer[MAX_LENGTH];
        printf("%s ", questions[i].question);
        scanf("%s", answer);
        if (is_correct(i, answer[0])) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect.\n");
        }
    }
    printf("Your final score is %d out of %d.\n", score, MAX_QUESTIONS);
}

int main() {
    quiz();
    return 0;
}