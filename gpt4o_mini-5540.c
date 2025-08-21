//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4
#define MAX_NAME_LENGTH 100
#define MAX_FILE_LENGTH 100

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int correctOption;
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

void loadQuestions(Question *questions) {
    // Sample questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].correctOption = 2;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].correctOption = 1;

    strcpy(questions[2].question, "What is the boiling point of water?");
    strcpy(questions[2].options[0], "100 degrees Celsius");
    strcpy(questions[2].options[1], "90 degrees Celsius");
    strcpy(questions[2].options[2], "80 degrees Celsius");
    strcpy(questions[2].options[3], "70 degrees Celsius");
    questions[2].correctOption = 0;

    strcpy(questions[3].question, "Which planet is known as the Red Planet?");
    strcpy(questions[3].options[0], "Earth");
    strcpy(questions[3].options[1], "Mars");
    strcpy(questions[3].options[2], "Jupiter");
    strcpy(questions[3].options[3], "Saturn");
    questions[3].correctOption = 1;

    strcpy(questions[4].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[4].options[0], "Mark Twain");
    strcpy(questions[4].options[1], "Charles Dickens");
    strcpy(questions[4].options[2], "William Shakespeare");
    strcpy(questions[4].options[3], "J.K. Rowling");
    questions[4].correctOption = 2;
}

void takeExam(Question *questions, Student *student) {
    int answer, correctAnswers = 0;

    printf("Welcome to the Online Examination System, %s!\n", student->name);
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);
        if (answer - 1 == questions[i].correctOption) {
            correctAnswers++;
        }
    }
    
    student->score = correctAnswers;
    printf("\nYou scored: %d out of %d\n", student->score, MAX_QUESTIONS);
}

void saveResult(Student *student) {
    FILE *file = fopen("results.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(file, "Name: %s, Score: %d\n", student->name, student->score);
    fclose(file);
    printf("Result saved to results.txt\n");
}

void viewResults() {
    char line[256];
    FILE *file = fopen("results.txt", "r");
    if (file == NULL) {
        printf("No results found!\n");
        return;
    }
    printf("\nPrevious Results:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    Question questions[MAX_QUESTIONS];
    Student student;

    loadQuestions(questions);
    
    printf("Enter your name: ");
    fgets(student.name, MAX_NAME_LENGTH, stdin);
    student.name[strcspn(student.name, "\n")] = 0; // Remove newline character

    while (1) {
        int choice;
        printf("\nMenu:\n");
        printf("1. Take Exam\n");
        printf("2. View Results\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                takeExam(questions, &student);
                saveResult(&student);
                break;
            case 2:
                viewResults();
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }
    return 0;
}