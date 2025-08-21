//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION 5
#define MAX_LENGTH 256

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTION][MAX_LENGTH];
    int correctAnswer;
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int totalQuestions;
} Exam;

void addQuestion(Exam *exam);
void conductExam(Exam *exam);
void displayResults(int score, int total);

int main() {
    Exam exam;
    exam.totalQuestions = 0;

    int choice;
    do {
        printf("\nWelcome to the Online Examination System!\n");
        printf("1. Add Question\n");
        printf("2. Conduct Exam\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                if (exam.totalQuestions < MAX_QUESTIONS) {
                    addQuestion(&exam);
                } else {
                    printf("Maximum number of questions reached.\n");
                }
                break;
            case 2:
                conductExam(&exam);
                break;
            case 3:
                printf("Exiting the exam system. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 3);

    return 0;
}

void addQuestion(Exam *exam) {
    Question newQuestion;
    printf("Enter the question: ");
    fgets(newQuestion.question, MAX_LENGTH, stdin);
    newQuestion.question[strcspn(newQuestion.question, "\n")] = 0; // Remove newline character

    printf("Enter the number of options (2 to 5): ");
    int numOptions;
    scanf("%d", &numOptions);
    getchar(); // consume newline

    for (int i = 0; i < numOptions; i++) {
        printf("Enter option %d: ", i + 1);
        fgets(newQuestion.options[i], MAX_LENGTH, stdin);
        newQuestion.options[i][strcspn(newQuestion.options[i], "\n")] = 0; // Remove newline character
    }

    printf("Enter the index of the correct answer (1 to %d): ", numOptions);
    scanf("%d", &newQuestion.correctAnswer);
    newQuestion.correctAnswer--; // Convert to 0-based index
    getchar(); // consume newline

    exam->questions[exam->totalQuestions++] = newQuestion;
    printf("Question added successfully! Total Questions: %d\n", exam->totalQuestions);
}

void conductExam(Exam *exam) {
    if (exam->totalQuestions == 0) {
        printf("No questions available. Please add questions first.\n");
        return;
    }

    int score = 0;

    for (int i = 0; i < exam->totalQuestions; i++) {
        printf("\nQ%d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTION && exam->questions[i].options[j][0] != '\0'; j++) {
            printf("   %d. %s\n", j + 1, exam->questions[i].options[j]);
        }
        int answer;
        printf("Your answer (1-%d): ", MAX_OPTION);
        scanf("%d", &answer);
        getchar(); // consume newline

        if (answer - 1 == exam->questions[i].correctAnswer) {
            printf("Correct answer!\n");
            score++;
        } else {
            printf("Wrong answer! The correct answer was: %d. %s\n",
                   exam->questions[i].correctAnswer + 1, 
                   exam->questions[i].options[exam->questions[i].correctAnswer]);
        }
    }

    displayResults(score, exam->totalQuestions);
}

void displayResults(int score, int total) {
    printf("\nYour Score: %d out of %d\n", score, total);
    float percentage = ((float)score / total) * 100;
    printf("Percentage: %.2f%%\n", percentage);
    
    if (percentage >= 75) {
        printf("Congratulations! You passed the exam!\n");
    } else {
        printf("Better luck next time!\n");
    }
}