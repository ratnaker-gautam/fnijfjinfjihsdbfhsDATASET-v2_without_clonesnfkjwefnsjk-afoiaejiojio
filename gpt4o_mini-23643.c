//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_STRING_LEN 256

typedef struct {
    char question[MAX_STRING_LEN];
    char options[MAX_OPTIONS][MAX_STRING_LEN];
    int answer; // Index of correct answer (0-based)
} Question;

typedef struct {
    char name[MAX_STRING_LEN];
    int totalQuestions;
    int score;
    Question questions[MAX_QUESTIONS];
} Exam;

void addQuestion(Exam *exam, const char *question, const char *options[MAX_OPTIONS], int answer) {
    if (exam->totalQuestions >= MAX_QUESTIONS) {
        printf("Too many questions in the exam!\n");
        return;
    }
    
    strcpy(exam->questions[exam->totalQuestions].question, question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        strcpy(exam->questions[exam->totalQuestions].options[i], options[i]);
    }
    exam->questions[exam->totalQuestions].answer = answer;
    exam->totalQuestions++;
}

void conductExam(Exam *exam) {
    printf("Exam for %s has started!\n", exam->name);
    for (int i = 0; i < exam->totalQuestions; i++) {
        printf("Q%d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("  %d. %s\n", j + 1, exam->questions[i].options[j]);
        }
        
        int userAnswer;
        while (1) {
            printf("Your answer (1-%d): ", MAX_OPTIONS);
            scanf("%d", &userAnswer);
            if (userAnswer >= 1 && userAnswer <= MAX_OPTIONS) {
                break;
            } else {
                printf("Invalid answer! Please try again.\n");
            }
        }
        
        if (userAnswer - 1 == exam->questions[i].answer) {
            printf("Correct!\n");
            exam->score++;
        } else {
            printf("Wrong! The correct answer was: %d. %s\n", exam->questions[i].answer + 1,
                   exam->questions[i].options[exam->questions[i].answer]);
        }
    }

    printf("Exam completed! Your score: %d out of %d\n", exam->score, exam->totalQuestions);
}

void displayStatistics(const Exam *exam) {
    printf("Exam Statistics for %s\n", exam->name);
    printf("Total Questions: %d\n", exam->totalQuestions);
    printf("Score: %d\n", exam->score);
}

int main() {
    Exam exam;
    strcpy(exam.name, "Paranoid Programming Exam");
    exam.totalQuestions = 0;
    exam.score = 0;

    // Adding questions suspiciously
    const char *options1[MAX_OPTIONS] = {"Option A", "Option B", "Option C", "Option D"};
    addQuestion(&exam, "What is 2 + 2?", options1, 1);
    
    const char *options2[MAX_OPTIONS] = {"Python", "C", "Java", "Ruby"};
    addQuestion(&exam, "Which language is not compiled?", options2, 2);
    
    const char *options3[MAX_OPTIONS] = {"Paris", "Berlin", "Madrid", "London"};
    addQuestion(&exam, "What is the capital of France?", options3, 0);
    
    const char *options4[MAX_OPTIONS] = {"Element", "Compound", "Mixture", "Solution"};
    addQuestion(&exam, "What is made of two or more elements?", options4, 1);

    // Conduct exam
    conductExam(&exam);

    // Display statistics
    displayStatistics(&exam);
    
    // Seemingly paranoid cleanup code
    memset(&exam, 0, sizeof(Exam)); // Zero out so no possibility of sensitive data exposure

    return 0;
}