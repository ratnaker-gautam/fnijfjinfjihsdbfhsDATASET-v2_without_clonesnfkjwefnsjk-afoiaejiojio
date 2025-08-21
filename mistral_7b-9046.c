//MISTRAL-7B DATASET v1.0 Category: Online Examination System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4
#define MAX_CHAR 50
// Student structure
typedef struct {
    char id[MAX_CHAR];
    char password[MAX_CHAR];
} Student;
// Question structure
typedef struct {
    char question[MAX_CHAR];
    char options[MAX_OPTIONS][MAX_CHAR];
    char answer[MAX_CHAR];
} Question;
// Function to read student input
void readStudentInput(Student *student) {
    printf("Enter Student ID: ");
    scanf("%s", student->id);
    printf("Enter Password: ");
    scanf("%s", student->password);
}
// Function to display question and options
void displayQuestion(Question question) {
    printf("\n%s\n", question.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i+1, question.options[i]);
    }
}
// Function to check student answer
int checkAnswer(Question question, char answer[]) {
    for (int i = 0; i < MAX_OPTIONS; i++) {
        if (strcmp(question.answer, question.options[i]) == 0 && strcmp(answer, question.options[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
// Function to validate student input
int validateStudent(Student student, Question questions[MAX_QUESTIONS]) {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i]);
        char answer[MAX_CHAR];
        printf("Enter your answer: ");
        scanf("%s", answer);
        if (checkAnswer(questions[i], answer) == 1) {
            printf("Correct!\n");
        } else {
            printf("Incorrect! The correct answer was: %s\n", questions[i].answer);
            return 0;
        }
    }
    printf("\nCongratulations! You have completed the examination.\n");
    return 1;
}
// Function to initialize questions
Question initializeQuestions() {
    Question question;
    strcpy(question.question, "What is the capital city of France?");
    strcpy(question.options[0], "Berlin");
    strcpy(question.options[1], "Paris");
    strcpy(question.options[2], "London");
    strcpy(question.options[3], "Madrid");
    strcpy(question.answer, "Paris");
    return question;
}
// Main function
int main() {
    Question questions[MAX_QUESTIONS];
    Student student;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        questions[i] = initializeQuestions();
    }
    readStudentInput(&student);
    if (strcmp(student.id, "admin") != 0 || strcmp(student.password, "password") != 0) {
        printf("Invalid ID or Password!\n");
        return 1;
    }
    int result = validateStudent(student, questions);
    if (result == 1) {
        printf("Your score is: %d\n", MAX_QUESTIONS);
    }
    return 0;
}