//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION_LENGTH 50
#define MAX_NAME_LENGTH 100
#define MAX_ID_LENGTH 20

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int correctAnswer; // 0 for option 1, 3 for option 4
} Question;

typedef struct {
    char studentName[MAX_NAME_LENGTH];
    char studentID[MAX_ID_LENGTH];
    int score;
} Student;

Question questions[MAX_QUESTIONS];
int totalQuestions = 0;

void addQuestion(char *question_text, char options[][MAX_OPTION_LENGTH], int correctAnswer) {
    if (totalQuestions < MAX_QUESTIONS) {
        strcpy(questions[totalQuestions].question, question_text);
        for (int i = 0; i < 4; i++) {
            strcpy(questions[totalQuestions].options[i], options[i]);
        }
        questions[totalQuestions].correctAnswer = correctAnswer;
        totalQuestions++;
    } else {
        printf("Question limit reached!\n");
    }
}

void startExam(Student *student) {
    printf("Starting exam for %s (ID: %s)\n", student->studentName, student->studentID);
    student->score = 0;

    for (int i = 0; i < totalQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("  %d. %s\n", j + 1, questions[i].options[j]);
        }

        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);

        if (answer - 1 == questions[i].correctAnswer) {
            printf("Correct!\n");
            student->score += 1;
        } else {
            printf("Wrong! The correct answer was: %s\n", questions[i].options[questions[i].correctAnswer]);
        }
    }
    printf("\nExam finished! Your score: %d/%d\n", student->score, totalQuestions);
}

void printInstructions() {
    printf("Welcome to the Online Examination System!\n");
    printf("Instructions:\n");
    printf("1. Enter your name and ID to start.\n");
    printf("2. Answer each question by entering the number corresponding to your choice.\n");
    printf("3. At the end, your score will be displayed.\n");
}

int main() {
    printInstructions();

    Student student;
    printf("Enter your name: ");
    fgets(student.studentName, MAX_NAME_LENGTH, stdin);
    student.studentName[strcspn(student.studentName, "\n")] = 0; // Removing trailing newline

    printf("Enter your student ID: ");
    fgets(student.studentID, MAX_ID_LENGTH, stdin);
    student.studentID[strcspn(student.studentID, "\n")] = 0; // Removing trailing newline

    char options[][MAX_OPTION_LENGTH] = {
        "C Programming",
        "Java Programming",
        "Python Programming",
        "JavaScript Programming"
    };
    addQuestion("Which programming language is taught in this exam?", options, 0);

    char options2[][MAX_OPTION_LENGTH] = {
        "HTML",
        "C++",
        "CSS",
        "C#"
    };
    addQuestion("Which language is mainly used for web development?", options2, 0);
    
    char options3[][MAX_OPTION_LENGTH] = {
        "1",
        "0",
        "2",
        "3"
    };
    addQuestion("What will be the output of printf(\"%d\", 1 == 1); in C?", options3, 1);
    
    startExam(&student);

    return 0;
}