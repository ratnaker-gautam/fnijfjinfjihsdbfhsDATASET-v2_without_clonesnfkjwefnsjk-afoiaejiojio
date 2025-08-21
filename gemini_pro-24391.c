//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct question {
    char *question;
    char *answers[4];
    int correct_answer;
};

struct exam {
    char *name;
    int num_questions;
    struct question questions[100];
};

void create_exam(struct exam *exam, char *name, int num_questions) {
    exam->name = name;
    exam->num_questions = num_questions;

    for (int i = 0; i < num_questions; i++) {
        exam->questions[i].question = malloc(100);
        for (int j = 0; j < 4; j++) {
            exam->questions[i].answers[j] = malloc(100);
        }
    }
}

void free_exam(struct exam *exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        free(exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            free(exam->questions[i].answers[j]);
        }
    }
}

void take_exam(struct exam *exam) {
    int score = 0;

    for (int i = 0; i < exam->num_questions; i++) {
        printf("%s\n", exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, exam->questions[i].answers[j]);
        }

        int answer;
        scanf("%d", &answer);

        if (answer == exam->questions[i].correct_answer) {
            score++;
        }
    }

    printf("Your score is %d out of %d\n", score, exam->num_questions);
}

int main() {
    struct exam exam;
    create_exam(&exam, "C Online Examination System", 10);

    exam.questions[0].question = "What is the output of the following C code?\n\nint main() {\n    int a = 10;\n    printf(\"%d\", a++);\n    return 0;\n}";
    exam.questions[0].answers[0] = "9";
    exam.questions[0].answers[1] = "10";
    exam.questions[0].answers[2] = "11";
    exam.questions[0].answers[3] = "Compilation error";
    exam.questions[0].correct_answer = 1;

    exam.questions[1].question = "What is the output of the following C code?\n\nint main() {\n    int a = 10;\n    printf(\"%d\", ++a);\n    return 0;\n}";
    exam.questions[1].answers[0] = "9";
    exam.questions[1].answers[1] = "10";
    exam.questions[1].answers[2] = "11";
    exam.questions[1].answers[3] = "Compilation error";
    exam.questions[1].correct_answer = 2;

    // Add more questions here...

    take_exam(&exam);

    free_exam(&exam);

    return 0;
}