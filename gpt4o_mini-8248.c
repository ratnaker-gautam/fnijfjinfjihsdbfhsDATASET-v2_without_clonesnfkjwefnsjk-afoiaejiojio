//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 50
#define MAX_NAME_LENGTH 100

typedef struct {
    char question[MAX_OPTION_LENGTH];
    char options[4][MAX_OPTION_LENGTH];
    char answer; // Correct answer option (A, B, C, D)
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

void displayQuestion(Question q, int questionNumber);
void evaluateResponse(Question q, char response, Student* student);
void printResults(Student student);
void enterStudentDetails(Student* student);
void startQuiz(Question questions[], int numQuestions, Student* student);

int main() {
    Question questions[MAX_QUESTIONS] = {
        {"What is the capital of France?", {"A) Berlin", "B) Paris", "C) Madrid", "D) Rome"}, 'B'},
        {"Which language is primarily spoken in Brazil?", {"A) Spanish", "B) Portuguese", "C) English", "D) French"}, 'B'},
        {"What is the largest planet in our solar system?", {"A) Earth", "B) Mars", "C) Jupiter", "D) Saturn"}, 'C'},
        {"Who wrote 'Romeo and Juliet'?", {"A) Mark Twain", "B) Charles Dickens", "C) William Shakespeare", "D) Ernest Hemingway"}, 'C'},
        {"How many continents are there?", {"A) 5", "B) 6", "C) 7", "D) 8"}, 'C'},
        {"Which gas do plants absorb from the atmosphere?", {"A) Oxygen", "B) Nitrogen", "C) Carbon Dioxide", "D) Hydrogen"}, 'C'},
        {"What is the boiling point of water?", {"A) 90°C", "B) 100°C", "C) 110°C", "D) 120°C"}, 'B'},
        {"What is the square root of 64?", {"A) 6", "B) 7", "C) 8", "D) 9"}, 'C'},
        {"Which planet is known as the Red Planet?", {"A) Venus", "B) Mars", "C) Jupiter", "D) Saturn"}, 'B'},
        {"What is the chemical symbol for gold?", {"A) Fe", "B) Au", "C) Ag", "D) Pb"}, 'B'},
    };
    Student student;

    printf("Welcome to the Online Examination System!\n");
    enterStudentDetails(&student);
    startQuiz(questions, MAX_QUESTIONS, &student);
    printResults(student);
    
    return 0;
}

void enterStudentDetails(Student* student) {
    printf("Enter your name: ");
    fgets(student->name, MAX_NAME_LENGTH, stdin);
    student->name[strcspn(student->name, "\n")] = 0; // Remove newline character
    student->score = 0;
}

void startQuiz(Question questions[], int numQuestions, Student* student) {
    char response;

    for (int i = 0; i < numQuestions; i++) {
        displayQuestion(questions[i], i + 1);
        printf("Your answer: ");
        scanf(" %c", &response);
        evaluateResponse(questions[i], response, student);
    }
}

void displayQuestion(Question q, int questionNumber) {
    printf("\nQuestion %d: %s\n", questionNumber, q.question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", q.options[i]);
    }
}

void evaluateResponse(Question q, char response, Student* student) {
    if (response == q.answer) {
        printf("Correct!\n");
        student->score += 10; // Increment score by 10 for correct answer
    } else {
        printf("Incorrect! The correct answer is: %c\n", q.answer);
    }
}

void printResults(Student student) {
    printf("\nExam completed, %s!\n", student.name);
    printf("Your total score is: %d\n", student.score);
}