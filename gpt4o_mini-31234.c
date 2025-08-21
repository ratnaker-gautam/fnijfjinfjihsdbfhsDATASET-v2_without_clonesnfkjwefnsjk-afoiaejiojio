//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_CANDIDATES 10
#define MAX_OPTION_LENGTH 100

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int correctAnswer; // Storing as index (0 to 3)
} Question;

typedef struct {
    char name[50];
    int score;
} Candidate;

Question exam[MAX_QUESTIONS];
Candidate candidates[MAX_CANDIDATES];
int candidateCount = 0;

void initializeQuestions() {
    strcpy(exam[0].question, "What is the capital of France?");
    strcpy(exam[0].options[0], "Berlin");
    strcpy(exam[0].options[1], "Madrid");
    strcpy(exam[0].options[2], "Paris");
    strcpy(exam[0].options[3], "Lisbon");
    exam[0].correctAnswer = 2;

    strcpy(exam[1].question, "Which is the smallest prime number?");
    strcpy(exam[1].options[0], "0");
    strcpy(exam[1].options[1], "1");
    strcpy(exam[1].options[2], "2");
    strcpy(exam[1].options[3], "3");
    exam[1].correctAnswer = 2;

    strcpy(exam[2].question, "Who wrote 'To Kill a Mockingbird'?");
    strcpy(exam[2].options[0], "Harper Lee");
    strcpy(exam[2].options[1], "J.K. Rowling");
    strcpy(exam[2].options[2], "Mark Twain");
    strcpy(exam[2].options[3], "Ernest Hemingway");
    exam[2].correctAnswer = 0;

    strcpy(exam[3].question, "What is the largest ocean on Earth?");
    strcpy(exam[3].options[0], "Atlantic Ocean");
    strcpy(exam[3].options[1], "Indian Ocean");
    strcpy(exam[3].options[2], "Arctic Ocean");
    strcpy(exam[3].options[3], "Pacific Ocean");
    exam[3].correctAnswer = 3;

    strcpy(exam[4].question, "What is the chemical symbol for Gold?");
    strcpy(exam[4].options[0], "Ag");
    strcpy(exam[4].options[1], "Au");
    strcpy(exam[4].options[2], "Pb");
    strcpy(exam[4].options[3], "Fe");
    exam[4].correctAnswer = 1;
}

void conductExam(int candidateIndex) {
    printf("Exam for: %s\n", candidates[candidateIndex].name);
    candidates[candidateIndex].score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQ%d: %s\n", i + 1, exam[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, exam[i].options[j]);
        }

        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);
        
        if (answer - 1 == exam[i].correctAnswer) {
            printf("Correct!\n");
            candidates[candidateIndex].score++;
        } else {
            printf("Incorrect! The correct answer was: %s\n", exam[i].options[exam[i].correctAnswer]);
        }
    }

    printf("\nTotal Score for %s: %d/%d\n\n", candidates[candidateIndex].name, candidates[candidateIndex].score, MAX_QUESTIONS);
}

void registerCandidate() {
    if (candidateCount >= MAX_CANDIDATES) {
        printf("Candidate limit reached!\n");
        return;
    }

    printf("Enter candidate name: ");
    scanf("%s", candidates[candidateCount].name);
    conductExam(candidateCount);
    candidateCount++;
}

void displayScores() {
    printf("\nExam Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d\n", candidates[i].name, candidates[i].score);
    }
}

int main() {
    initializeQuestions();

    int choice;
    
    do {
        printf("Online Examination System Menu:\n");
        printf("1. Register Candidate\n");
        printf("2. Display Scores\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerCandidate();
                break;
            case 2:
                displayScores();
                break;
            case 3:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}