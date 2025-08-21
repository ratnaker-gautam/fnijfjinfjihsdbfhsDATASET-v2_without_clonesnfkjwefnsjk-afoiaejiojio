//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWER_LENGTH 256
#define MAX_TITLE_LENGTH 50

typedef struct {
    char question[MAX_ANSWER_LENGTH];
    char options[4][MAX_ANSWER_LENGTH];
    int correctOption; // 0 based index
} Question;

typedef struct {
    char title[MAX_TITLE_LENGTH];
    int questionCount;
    Question questions[MAX_QUESTIONS];
} Exam;

void addQuestion(Exam* exam) {
    if (exam->questionCount >= MAX_QUESTIONS) {
        printf("Cannot add more questions, limit reached.\n");
        return;
    }
    Question* q = &exam->questions[exam->questionCount];
    printf("Enter the question: ");
    getchar(); // to consume newline
    fgets(q->question, sizeof(q->question), stdin);
    strtok(q->question, "\n"); // remove newline character

    for (int i = 0; i < 4; i++) {
        printf("Enter option %d: ", i + 1);
        fgets(q->options[i], sizeof(q->options[i]), stdin);
        strtok(q->options[i], "\n"); // remove newline character
    }

    printf("Enter correct option (1-4): ");
    scanf("%d", &q->correctOption);
    q->correctOption--; // convert to 0 based index

    exam->questionCount++;
    printf("Question added successfully!\n");
}

void displayExam(Exam* exam) {
    printf("\nExam Title: %s\n", exam->title);
    for (int i = 0; i < exam->questionCount; i++) {
        Question* q = &exam->questions[i];
        printf("\nQ%d: %s\n", i + 1, q->question);
        for (int j = 0; j < 4; j++) {
            printf("   %d: %s\n", j + 1, q->options[j]);
        }
    }
}

void takeExam(Exam* exam) {
    int score = 0;
    printf("\nStarting Exam: %s\n", exam->title);
    for (int i = 0; i < exam->questionCount; i++) {
        Question* q = &exam->questions[i];
        int answer;
        printf("\nQ%d: %s\n", i + 1, q->question);
        for (int j = 0; j < 4; j++) {
            printf("   %d: %s\n", j + 1, q->options[j]);
        }
        printf("Your answer (1-4): ");
        scanf("%d", &answer);
        if (answer - 1 == q->correctOption) {
            score++;
            printf("Correct!\n");
        } else {
            printf("Wrong! Correct answer was: %d\n", q->correctOption + 1);
        }
    }
    printf("\nYour total score: %d out of %d\n", score, exam->questionCount);
}

void saveExamToFile(Exam* exam) {
    FILE* file = fopen("exam_data.txt", "w");
    if (!file) {
        printf("Error opening file for writing!\n");
        return;
    }
    fprintf(file, "%s\n%d\n", exam->title, exam->questionCount);
    for (int i = 0; i < exam->questionCount; i++) {
        Question* q = &exam->questions[i];
        fprintf(file, "%s\n", q->question);
        for (int j = 0; j < 4; j++) {
            fprintf(file, "%s\n", q->options[j]);
        }
        fprintf(file, "%d\n", q->correctOption + 1);
    }
    fclose(file);
    printf("Exam data saved to exam_data.txt\n");
}

void loadExamFromFile(Exam* exam) {
    FILE* file = fopen("exam_data.txt", "r");
    if (!file) {
        printf("Error opening file for reading!\n");
        return;
    }
    fscanf(file, "%[^\n]\n", exam->title);
    fscanf(file, "%d\n", &exam->questionCount);
    for (int i = 0; i < exam->questionCount; i++) {
        Question* q = &exam->questions[i];
        fscanf(file, "%[^\n]\n", q->question);
        for (int j = 0; j < 4; j++) {
            fscanf(file, "%[^\n]\n", q->options[j]);
        }
        fscanf(file, "%d\n", &q->correctOption);
        q->correctOption--; // Store 0 based index
    }
    fclose(file);
    printf("Exam data loaded successfully!\n");
}

int main() {
    Exam exam;
    exam.questionCount = 0;

    int choice;
    do {
        printf("\nOnline Examination System\n");
        printf("1. Add Question\n");
        printf("2. Display Exam\n");
        printf("3. Take Exam\n");
        printf("4. Save Exam Data\n");
        printf("5. Load Exam Data\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addQuestion(&exam);
                break;
            case 2:
                displayExam(&exam);
                break;
            case 3:
                takeExam(&exam);
                break;
            case 4:
                saveExamToFile(&exam);
                break;
            case 5:
                loadExamFromFile(&exam);
                break;
            case 0:
                printf("Exiting system.\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 0);

    return 0;
}