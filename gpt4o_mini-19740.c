//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define QUESTION_LENGTH 256
#define OPTION_LENGTH 100
#define ANSWER_LENGTH 10
#define FILENAME "questions.txt"

typedef struct Question {
    char question[QUESTION_LENGTH];
    char options[MAX_OPTIONS][OPTION_LENGTH];
    char answer[ANSWER_LENGTH];
} Question;

int loadQuestions(Question questions[], const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file: %s\n", filename);
        return -1;
    }
    
    int count = 0;
    while (fgets(questions[count].question, QUESTION_LENGTH, file)) {
        strtok(questions[count].question, "\n"); // Remove newline
        
        for (int i = 0; i < MAX_OPTIONS; i++) {
            fgets(questions[count].options[i], OPTION_LENGTH, file);
            strtok(questions[count].options[i], "\n"); // Remove newline
        }
        
        fgets(questions[count].answer, ANSWER_LENGTH, file);
        strtok(questions[count].answer, "\n"); // Remove newline
        count++;
    }
    
    fclose(file);
    return count;
}

void displayQuestion(Question q) {
    printf("\nQuestion: %s\n", q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("  %c) %s\n", 'A' + i, q.options[i]);
    }
}

char getUserAnswer() {
    char answer;
    printf("Your answer (A/B/C/D): ");
    scanf(" %c", &answer);
    return answer;
}

int calculateScore(Question questions[], int questionCount, char userAnswers[]) {
    int score = 0;
    for (int i = 0; i < questionCount; i++) {
        if (userAnswers[i] == questions[i].answer[0]) {
            score++;
        }
    }
    return score;
}

void takeExam(Question questions[], int questionCount) {
    char userAnswers[MAX_QUESTIONS];
    
    printf("=== Online Examination ===\n");
    for (int i = 0; i < questionCount; i++) {
        displayQuestion(questions[i]);
        userAnswers[i] = getUserAnswer();
    }

    int score = calculateScore(questions, questionCount, userAnswers);
    printf("\nYour score: %d out of %d\n", score, questionCount);
}

int main() {
    Question questions[MAX_QUESTIONS];
    int questionCount = loadQuestions(questions, FILENAME);
    
    if (questionCount <= 0) {
        printf("No questions loaded. Exiting...\n");
        return 1;
    }

    takeExam(questions, questionCount);
    return 0;
}