//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBJECTS 5
#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_STUDENTS 100

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int correctOption;
} Question;

typedef struct {
    char name[50];
    int id;
    int scores[MAX_SUBJECTS];
} Student;

typedef struct {
    char subjectName[50];
    Question questions[MAX_QUESTIONS];
    int questionCount;
} Subject;

Subject subjects[MAX_SUBJECTS];
Student students[MAX_STUDENTS];
int studentCount = 0;

void initializeSubjects() {
    for (int i = 0; i < MAX_SUBJECTS; i++) {
        printf("Enter the subject name for subject %d: ", i + 1);
        getchar(); // clear newline from previous input
        fgets(subjects[i].subjectName, 50, stdin);
        subjects[i].subjectName[strcspn(subjects[i].subjectName, "\n")] = 0; // remove newline

        printf("How many questions for %s? ", subjects[i].subjectName);
        scanf("%d", &subjects[i].questionCount);

        for (int j = 0; j < subjects[i].questionCount; j++) {
            printf("Enter question %d: ", j + 1);
            getchar(); // clear newline
            fgets(subjects[i].questions[j].question, 256, stdin);
            subjects[i].questions[j].question[strcspn(subjects[i].questions[j].question, "\n")] = 0; // remove newline

            printf("Enter 4 options for question %d:\n", j + 1);
            for (int k = 0; k < MAX_OPTIONS; k++) {
                printf("Option %d: ", k + 1);
                fgets(subjects[i].questions[j].options[k], 256, stdin);
                subjects[i].questions[j].options[k][strcspn(subjects[i].questions[j].options[k], "\n")] = 0; // remove newline
            }

            printf("Enter the correct option number (1-%d): ", MAX_OPTIONS);
            scanf("%d", &subjects[i].questions[j].correctOption);
            subjects[i].questions[j].correctOption--; // store as index (0-3)
        }
    }
}

void registerStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Maximum number of students registered.\n");
        return;
    }

    Student newStudent;
    printf("Enter student name: ");
    getchar(); // clear newline
    fgets(newStudent.name, 50, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0; // remove newline

    printf("Enter student ID: ");
    scanf("%d", &newStudent.id);

    for (int i = 0; i < MAX_SUBJECTS; i++) {
        newStudent.scores[i] = 0; // Initialize scores to 0
    }

    students[studentCount++] = newStudent;
    printf("Student registered: %s with ID: %d\n", newStudent.name, newStudent.id);
}

void conductExamination(int studentIndex) {
    for (int i = 0; i < MAX_SUBJECTS; i++) {
        printf("\n--- Examination for %s ---\n", subjects[i].subjectName);
        for (int j = 0; j < subjects[i].questionCount; j++) {
            printf("\nQ%d: %s\n", j + 1, subjects[i].questions[j].question);
            for (int k = 0; k < MAX_OPTIONS; k++) {
                printf("%d. %s\n", k + 1, subjects[i].questions[j].options[k]);
            }

            int answer;
            printf("Your answer (1-%d): ", MAX_OPTIONS);
            scanf("%d", &answer);
            if (answer - 1 == subjects[i].questions[j].correctOption) {
                printf("Correct! You've earned 1 point.\n");
                students[studentIndex].scores[i]++;
            } else {
                printf("Incorrect. The correct answer was option %d.\n", subjects[i].questions[j].correctOption + 1);
            }
        }
        printf("Your score for %s: %d/%d\n", subjects[i].subjectName, students[studentIndex].scores[i], subjects[i].questionCount);
    }
}

void displayResults() {
    for (int i = 0; i < studentCount; i++) {
        printf("\n--- Results for %s (ID: %d) ---\n", students[i].name, students[i].id);
        for (int j = 0; j < MAX_SUBJECTS; j++) {
            printf("Score in %s: %d/%d\n", subjects[j].subjectName, students[i].scores[j], subjects[j].questionCount);
        }
    }
}

int main() {
    int choice;
    do {
        printf("\n--- Online Examination System ---\n");
        printf("1. Initialize Subjects\n");
        printf("2. Register Student\n");
        printf("3. Conduct Examination\n");
        printf("4. Display Results\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                initializeSubjects();
                break;
            case 2:
                registerStudent();
                break;
            case 3:
                if (studentCount == 0) {
                    printf("No students registered yet.\n");
                } else {
                    int studentIndex;
                    printf("Enter student ID (0 to %d): ", studentCount - 1);
                    scanf("%d", &studentIndex);
                    if(studentIndex < 0 || studentIndex >= studentCount) {
                        printf("Invalid student ID.\n");
                    } else {
                        conductExamination(studentIndex);
                    }
                }
                break;
            case 4:
                displayResults();
                break;
            case 5:
                printf("Exiting. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}