//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int correctAnswer; // Index of the correct answer
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int questionCount;
} Exam;

void initializeExam(Exam *exam) {
    exam->questionCount = 0;
}

void addQuestion(Exam *exam, char *questionText, char options[MAX_OPTIONS][MAX_LENGTH], int correctAnswer) {
    if (exam->questionCount < MAX_QUESTIONS) {
        strcpy(exam->questions[exam->questionCount].question, questionText);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(exam->questions[exam->questionCount].options[i], options[i]);
        }
        exam->questions[exam->questionCount].correctAnswer = correctAnswer;
        exam->questionCount++;
    } else {
        printf("Cannot add more questions. Maximum limit reached.\n");
    }
}

void conductExam(Exam *exam) {
    int score = 0;
    int userAnswer;

    for (int i = 0; i < exam->questionCount; i++) {
        printf("Question %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("Option %d: %s\n", j + 1, exam->questions[i].options[j]);
        }
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &userAnswer);

        if (userAnswer - 1 == exam->questions[i].correctAnswer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was: %s\n", exam->questions[i].options[exam->questions[i].correctAnswer]);
        }
    }

    printf("You scored %d out of %d.\n", score, exam->questionCount);
}

void displayMenu() {
    printf("==================================\n");
    printf("         ONLINE EXAM SYSTEM       \n");
    printf("==================================\n");
    printf("1. Take the Exam\n");
    printf("2. Exit\n");
    printf("==================================\n");
}

int main() {
    Exam exam;
    initializeExam(&exam);

    // Sample questions
    char options1[MAX_OPTIONS][MAX_LENGTH] = {"Red", "Blue", "Green", "Yellow", "Black"};
    char options2[MAX_OPTIONS][MAX_LENGTH] = {"HTML", "CSS", "Java", "Python", "C++"};

    addQuestion(&exam, "What is the color of the sky?", options1, 1); // Correct answer: Blue
    addQuestion(&exam, "Which language is primarily used for web development?", options2, 1); // Correct answer: CSS

    int running = 1;
    while (running) {
        displayMenu();
        int choice;
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                conductExam(&exam);
                break;
            case 2:
                running = 0;
                printf("Exiting the exam system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}