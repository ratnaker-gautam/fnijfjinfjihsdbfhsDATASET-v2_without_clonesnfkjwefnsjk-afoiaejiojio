//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int answer; // stores the index of the correct answer
} Question;

typedef struct {
    char name[50];
    Question questions[MAX_QUESTIONS];
    int totalQuestions;
    int score;
} Exam;

void initializeExam(Exam *exam) {
    strcpy(exam->name, "C Programming Online Exam");
    exam->totalQuestions = 0;
    exam->score = 0;
}

void addQuestion(Exam *exam, char *questionText, char *options[], int correctAnswer) {
    if (exam->totalQuestions < MAX_QUESTIONS) {
        Question *q = &exam->questions[exam->totalQuestions];
        strcpy(q->question, questionText);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(q->options[i], options[i]);
        }
        q->answer = correctAnswer;
        exam->totalQuestions++;
    }
}

void takeExam(Exam *exam) {
    int answer;

    printf("Welcome to the %s!\n", exam->name);
    printf("You will be asked %d questions.\n\n", exam->totalQuestions);

    for (int i = 0; i < exam->totalQuestions; i++) {
        Question q = exam->questions[i];
        printf("Question %d: %s\n", i + 1, q.question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, q.options[j]);
        }

        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);
        
        if (answer - 1 == q.answer) {
            printf("Correct!\n\n");
            exam->score++;
        } else {
            printf("Incorrect! The correct answer was: %s\n\n", q.options[q.answer]);
        }
    }

    printf("Exam completed!\n");
    printf("Your score: %d out of %d\n", exam->score, exam->totalQuestions);
}

int main() {
    Exam exam;
    initializeExam(&exam);

    char *q1Options[MAX_OPTIONS] = {"Arrays", "Pointers", "Functions", "Structures"};
    addQuestion(&exam, "Which of the following is used to store multiple values?", q1Options, 0);

    char *q2Options[MAX_OPTIONS] = {"float", "int", "char", "all of the above"};
    addQuestion(&exam, "Which of the following is not a valid data type?", q2Options, 3);

    char *q3Options[MAX_OPTIONS] = {"++a", "a++", "a--", "all of the above"};
    addQuestion(&exam, "Which operator is used for incrementing a variable in C?", q3Options, 0);

    char *q4Options[MAX_OPTIONS] = {"break", "continue", "exit", "return"};
    addQuestion(&exam, "Which keyword is used to terminate a loop?", q4Options, 0);

    char *q5Options[MAX_OPTIONS] = {"malloc", "calloc", "free", "realloc"};
    addQuestion(&exam, "Which function is used to allocate memory dynamically?", q5Options, 0);

    char *q6Options[MAX_OPTIONS] = {"head", "tail", "memory", "pointer"};
    addQuestion(&exam, "In C, what do we call a variable that holds the address of another variable?", q6Options, 3);

    char *q7Options[MAX_OPTIONS] = {"int", "void", "bool", "char"};
    addQuestion(&exam, "Which data type can hold a binary value?", q7Options, 2);

    char *q8Options[MAX_OPTIONS] = {"printf", "scanf", "malloc", "both printf and scanf"};
    addQuestion(&exam, "Which function is used to print data to the console?", q8Options, 0);

    char *q9Options[MAX_OPTIONS] = {"while", "for", "if", "switch"};
    addQuestion(&exam, "Which of the following is not a loop structure in C?", q9Options, 2);

    char *q10Options[MAX_OPTIONS] = {"None", "std", "void", "class"};
    addQuestion(&exam, "Which of the following is not a part of C Language?", q10Options, 2);
    
    takeExam(&exam);

    return 0;
}