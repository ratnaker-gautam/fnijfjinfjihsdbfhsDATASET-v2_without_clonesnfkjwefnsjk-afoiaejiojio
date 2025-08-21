//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    char *question;
    int num_answers;
    char **answers;
    int correct_answer;
} Question;

typedef struct {
    char *name;
    int num_questions;
    Question *questions;
    int *answers;
    int score;
} Exam;

Exam *create_exam(char *name, int num_questions) {
    Exam *exam = malloc(sizeof(Exam));
    exam->name = name;
    exam->num_questions = num_questions;
    exam->questions = malloc(sizeof(Question) * num_questions);
    exam->answers = malloc(sizeof(int) * num_questions);
    exam->score = 0;
    return exam;
}

void free_exam(Exam *exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        free(exam->questions[i].question);
        for (int j = 0; j < exam->questions[i].num_answers; j++) {
            free(exam->questions[i].answers[j]);
        }
        free(exam->questions[i].answers);
    }
    free(exam->questions);
    free(exam->answers);
    free(exam->name);
    free(exam);
}

Question *create_question(char *question, int num_answers, char **answers, int correct_answer) {
    Question *question_ptr = malloc(sizeof(Question));
    question_ptr->question = question;
    question_ptr->num_answers = num_answers;
    question_ptr->answers = answers;
    question_ptr->correct_answer = correct_answer;
    return question_ptr;
}

void add_question_to_exam(Exam *exam, Question *question) {
    exam->questions[exam->num_questions++] = *question;
}

void take_exam(Exam *exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        printf("%s\n", exam->questions[i].question);
        for (int j = 0; j < exam->questions[i].num_answers; j++) {
            printf("%d. %s\n", j + 1, exam->questions[i].answers[j]);
        }
        int answer;
        scanf("%d", &answer);
        exam->answers[i] = answer;
    }
}

void grade_exam(Exam *exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        if (exam->answers[i] == exam->questions[i].correct_answer) {
            exam->score++;
        }
    }
}

void print_exam_results(Exam *exam) {
    printf("Exam results for %s:\n", exam->name);
    printf("Score: %d/%d\n", exam->score, exam->num_questions);
}

int main() {
    Exam *exam = create_exam("C Online Examination", 10);
    add_question_to_exam(exam, create_question("What is the capital of France?", 4, (char *[]) {"Paris", "London", "Rome", "Madrid"}, 0));
    add_question_to_exam(exam, create_question("What is the largest ocean in the world?", 4, (char *[]) {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean"}, 0));
    add_question_to_exam(exam, create_question("What is the chemical symbol for gold?", 4, (char *[]) {"Au", "Ag", "Cu", "Fe"}, 0));
    add_question_to_exam(exam, create_question("What is the formula for the area of a circle?", 4, (char *[]) {"A = πr^2", "A = 2πr", "A = πd", "A = 4πr^2"}, 0));
    add_question_to_exam(exam, create_question("What is the name of the largest moon in the solar system?", 4, (char *[]) {"Ganymede", "Titan", "Callisto", "Europa"}, 0));
    add_question_to_exam(exam, create_question("What is the name of the first computer programming language?", 4, (char *[]) {"FORTRAN", "COBOL", "BASIC", "C"}, 0));
    add_question_to_exam(exam, create_question("What is the name of the inventor of the telephone?", 4, (char *[]) {"Alexander Graham Bell", "Thomas Edison", "Nikola Tesla", "Guglielmo Marconi"}, 0));
    add_question_to_exam(exam, create_question("What is the name of the first artificial satellite to orbit the Earth?", 4, (char *[]) {"Sputnik 1", "Explorer 1", "Vanguard 1", "Luna 1"}, 0));
    take_exam(exam);
    grade_exam(exam);
    print_exam_results(exam);
    free_exam(exam);
    return 0;
}