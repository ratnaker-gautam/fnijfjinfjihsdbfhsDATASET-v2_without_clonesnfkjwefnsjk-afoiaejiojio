//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 50
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][MAX_OPTION_LENGTH];
    int answer; // index of the correct answer
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int questionCount;
} Exam;

void addQuestion(Exam *exam) {
    if (exam->questionCount >= MAX_QUESTIONS) {
        printf("Cannot add more questions. The exam is full.\n");
        return;
    }
    
    Question newQuestion;
    printf("Enter the question: ");
    getchar();  // to clear the newline character
    fgets(newQuestion.question, sizeof(newQuestion.question), stdin);
    newQuestion.question[strcspn(newQuestion.question, "\n")] = 0; // Remove the newline character

    printf("Enter the number of options (max %d): ", MAX_OPTIONS);
    int numOptions;
    scanf("%d", &numOptions);
    numOptions = numOptions > MAX_OPTIONS ? MAX_OPTIONS : numOptions; // Limit options to MAX_OPTIONS

    for (int i = 0; i < numOptions; i++) {
        printf("Enter option %d: ", i + 1);
        getchar();  // to clear the newline character
        fgets(newQuestion.options[i], sizeof(newQuestion.options[i]), stdin);
        newQuestion.options[i][strcspn(newQuestion.options[i], "\n")] = 0; // Remove the newline character
    }

    printf("Enter the correct option number (1-%d): ", numOptions);
    scanf("%d", &newQuestion.answer);
    newQuestion.answer--; // Adjust to 0 index

    exam->questions[exam->questionCount] = newQuestion;
    exam->questionCount++;
    printf("Question added successfully.\n");
}

void takeExam(Exam *exam) {
    if (exam->questionCount == 0) {
        printf("No questions available to take the exam.\n");
        return;
    }

    int score = 0, answer;
    printf("Starting the exam. Answer the following questions:\n");

    for (int i = 0; i < exam->questionCount; i++) {
        printf("\n%s\n", exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS && j < exam->questionCount; j++) {
            printf("\t%d. %s\n", j + 1, exam->questions[i].options[j]);
        }
        
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);
        
        if (answer - 1 == exam->questions[i].answer) {
            score++;
        }
    }
    
    printf("\nYour score: %d out of %d\n", score, exam->questionCount);
}

void displayExam(Exam *exam) {
    if (exam->questionCount == 0) {
        printf("No questions available to display.\n");
        return;
    }

    for (int i = 0; i < exam->questionCount; i++) {
        printf("Question %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("\tOption %d: %s\n", j + 1, exam->questions[i].options[j]);
        }
        printf("\tCorrect Answer: Option %d\n", exam->questions[i].answer + 1);
    }
}

int main() {
    Exam exam;
    exam.questionCount = 0;
    int choice;

    while (1) {
        printf("\n==== Online Examination System ====\n");
        printf("1. Add Question\n");
        printf("2. Take Exam\n");
        printf("3. Display Exam\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addQuestion(&exam);
                break;
            case 2:
                takeExam(&exam);
                break;
            case 3:
                displayExam(&exam);
                break;
            case 4:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}