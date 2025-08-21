//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_QUESTIONS 5

typedef struct {
    char symbol[3];
    char name[20];
    char period[10];
    char group[10];
} Element;

Element elements[MAX_QUESTIONS] = {
    {"H", "Hydrogen", "1", "1"},
    {"He", "Helium", "1", "18"},
    {"Li", "Lithium", "2", "1"},
    {"Be", "Beryllium", "2", "2"},
    {"B", "Boron", "2", "13"}
};

void print_greeting() {
    printf("Welcome, noble scholar, to the Periodic Table Quiz!\n");
    printf("Prove your knowledge of the mystical elements!\n");
    printf("You shall answer %d questions. Prepare thyself!\n\n", MAX_QUESTIONS);
}

void ask_question(int index) {
    printf("Quest %d: What is the name of the element with the symbol '%s'?  \n", index + 1, elements[index].symbol);
}

int check_answer(int index, char *answer) {
    return strcasecmp(answer, elements[index].name) == 0;  // Compare case insensitively
}

void display_score(int correct_answers) {
    printf("\nThou hast answered %d out of %d questions correctly!\n", correct_answers, MAX_QUESTIONS);
    if (correct_answers == MAX_QUESTIONS) {
        printf("Thou art indeed a master of the elements!\n");
    } else if (correct_answers >= MAX_QUESTIONS / 2) {
        printf("Thou hast passed, but further study is required!\n");
    } else {
        printf("Alas! More knowledge of the elements is needed.\n");
    }
}

int main() {
    char answer[20];
    int correct_answers = 0;

    print_greeting();

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        ask_question(i);
        printf("Enter thy answer: ");
        fgets(answer, sizeof(answer), stdin);
        answer[strcspn(answer, "\n")] = 0;  // Remove trailing newline

        if (check_answer(i, answer)) {
            printf("Correct! Thou hast great knowledge, noble one.\n\n");
            correct_answers++;
        } else {
            printf("Incorrect. The correct answer is '%s'.\n\n", elements[i].name);
        }
    }

    display_score(correct_answers);
    return 0;
}