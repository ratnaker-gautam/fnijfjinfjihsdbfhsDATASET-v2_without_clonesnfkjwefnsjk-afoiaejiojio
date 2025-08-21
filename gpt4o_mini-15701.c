//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION_LENGTH 50
#define MAX_QUESTION_LENGTH 200
#define MAX_NAME_LENGTH 100

typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char options[4][MAX_OPTION_LENGTH];
    int answerIndex; // Store the index of the correct answer
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

void initializeQuestions(Question questions[], int *numQuestions) {
    *numQuestions = 5; // Initialize with some dummy questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Paris");
    strcpy(questions[0].options[2], "Rome");
    strcpy(questions[0].options[3], "Madrid");
    questions[0].answerIndex = 1; // Correct answer: Paris

    strcpy(questions[1].question, "Which is the smallest planet in our Solar System?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Mercury");
    strcpy(questions[1].options[3], "Venus");
    questions[1].answerIndex = 2; // Correct answer: Mercury

    strcpy(questions[2].question, "What is the boiling point of water?");
    strcpy(questions[2].options[0], "100 degrees Celsius");
    strcpy(questions[2].options[1], "90 degrees Celsius");
    strcpy(questions[2].options[2], "80 degrees Celsius");
    strcpy(questions[2].options[3], "70 degrees Celsius");
    questions[2].answerIndex = 0; // Correct answer: 100 degrees Celsius

    strcpy(questions[3].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[3].options[0], "Charles Dickens");
    strcpy(questions[3].options[1], "William Shakespeare");
    strcpy(questions[3].options[2], "Mark Twain");
    strcpy(questions[3].options[3], "Jane Austen");
    questions[3].answerIndex = 1; // Correct answer: William Shakespeare

    strcpy(questions[4].question, "What is the chemical symbol for water?");
    strcpy(questions[4].options[0], "CO2");
    strcpy(questions[4].options[1], "H2O");
    strcpy(questions[4].options[2], "O2");
    strcpy(questions[4].options[3], "NaCl");
    questions[4].answerIndex = 1; // Correct answer: H2O
}

void conductExam(Student *student, Question questions[], int numQuestions) {
    int answer;
    student->score = 0;
    printf("Starting the exam for %s...\n", student->name);
    
    for (int i = 0; i < numQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        
        printf("Your answer (1-4): ");
        scanf("%d", &answer);

        if (answer - 1 == questions[i].answerIndex) {
            printf("Correct!\n");
            student->score++;
        } else {
            printf("Incorrect! The correct answer was: %s\n", questions[i].options[questions[i].answerIndex]);
        }
    }
}

void displayResult(Student student, int totalQuestions) {
    printf("\nExam completed, %s!\n", student.name);
    printf("Your score: %d out of %d\n", student.score, totalQuestions);
}

int main() {
    Question questions[MAX_QUESTIONS];
    int numQuestions;
    Student student;

    printf("Welcome to the Online Examination System!\n");
    printf("Enter your name: ");
    fgets(student.name, MAX_NAME_LENGTH, stdin);
    student.name[strcspn(student.name, "\n")] = 0; // Remove newline character

    initializeQuestions(questions, &numQuestions);
    conductExam(&student, questions, numQuestions);
    displayResult(student, numQuestions);

    return 0;
}