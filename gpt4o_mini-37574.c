//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_LENGTH 256

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int answer; // index of the correct option (0-based)
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int count;
} Exam;

void addQuestion(Exam *exam, const char *question, const char *options[], int answer) {
    if (exam->count < MAX_QUESTIONS) {
        strcpy(exam->questions[exam->count].question, question);
        for (int i = 0; i < MAX_OPTIONS; ++i) {
            strcpy(exam->questions[exam->count].options[i], options[i]);
        }
        exam->questions[exam->count].answer = answer;
        exam->count++;
    } else {
        printf("Maximum number of questions reached.\n");
    }
}

void displayQuestion(Question *q, int questionNumber) {
    printf("Question %d: %s\n", questionNumber + 1, q->question);
    for (int i = 0; i < MAX_OPTIONS; ++i) {
        printf("%d. %s\n", i + 1, q->options[i]);
    }
}

int takeExam(Exam *exam) {
    int score = 0;
    for (int i = 0; i < exam->count; ++i) {
        displayQuestion(&exam->questions[i], i);
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        int userAnswer;
        scanf("%d", &userAnswer);
        if (userAnswer - 1 == exam->questions[i].answer) {
            score++;
        }
    }
    return score;
}

void displayResults(int score, int total) {
    printf("You scored %d out of %d.\n", score, total);
    float percentage = ((float)score / total) * 100;
    printf("Percentage: %.2f%%\n", percentage);
}

int main() {
    Exam exam;
    exam.count = 0;

    const char *options1[] = {"Option A", "Option B", "Option C", "Option D"};
    addQuestion(&exam, "What is the capital of France?", options1, 0);

    const char *options2[] = {"2", "3", "4", "5"};
    addQuestion(&exam, "How many continents are there?", options2, 1);

    const char *options3[] = {"HTML", "CSS", "Python", "Java"};
    addQuestion(&exam, "Which of the following is not a programming language?", options3, 0);

    const char *options4[] = {"32", "64", "128", "256"};
    addQuestion(&exam, "What is the maximum value of an unsigned 8-bit integer?", options4, 1);

    int totalQuestions = exam.count;
    int score = takeExam(&exam);
    displayResults(score, totalQuestions);

    return 0;
}