//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 50

struct Question {
    char text[256];
    char options[4][MAX_OPTION_LENGTH];
    char answer;
};

struct Exam {
    struct Question questions[MAX_QUESTIONS];
    int total_questions;
};

void load_questions(struct Exam *exam) {
    // Load questions into the exam
    exam->total_questions = 3;

    strcpy(exam->questions[0].text, "What is the capital of France?");
    strcpy(exam->questions[0].options[0], "A. Berlin");
    strcpy(exam->questions[0].options[1], "B. London");
    strcpy(exam->questions[0].options[2], "C. Paris");
    strcpy(exam->questions[0].options[3], "D. Madrid");
    exam->questions[0].answer = 'C';

    strcpy(exam->questions[1].text, "Which planet is known as the Red Planet?");
    strcpy(exam->questions[1].options[0], "A. Earth");
    strcpy(exam->questions[1].options[1], "B. Mars");
    strcpy(exam->questions[1].options[2], "C. Venus");
    strcpy(exam->questions[1].options[3], "D. Jupiter");
    exam->questions[1].answer = 'B';

    strcpy(exam->questions[2].text, "What is 2 + 2?");
    strcpy(exam->questions[2].options[0], "A. 3");
    strcpy(exam->questions[2].options[1], "B. 4");
    strcpy(exam->questions[2].options[2], "C. 5");
    strcpy(exam->questions[2].options[3], "D. 6");
    exam->questions[2].answer = 'B';
}

void take_exam(struct Exam *exam, char *results) {
    char user_answer;
    int score = 0;

    for (int i = 0; i < exam->total_questions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, exam->questions[i].text);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", exam->questions[i].options[j]);
        }

        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &user_answer);

        if (user_answer == exam->questions[i].answer) {
            score++;
        }
    }

    sprintf(results, "You scored %d out of %d.\n", score, exam->total_questions);
    printf("%s", results);
}

void save_result(const char *filename, char *results) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Unable to open file!");
        return;
    }

    fprintf(file, "%s\n", results);
    fclose(file);
}

int main() {
    struct Exam exam;
    char results[100];

    load_questions(&exam);
    printf("Welcome to the Online Examination System!\n");

    take_exam(&exam, results);
    save_result("results.txt", results);

    printf("Your result has been saved to 'results.txt'.\n");
    return 0;
}