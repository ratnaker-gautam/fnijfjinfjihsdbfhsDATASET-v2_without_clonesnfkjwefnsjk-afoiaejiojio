//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of questions
#define MAX_QUESTIONS 100

// Define the maximum length of a question
#define MAX_QUESTION_LENGTH 100

// Define the maximum number of choices per question
#define MAX_CHOICES 4

// Define the maximum length of a choice
#define MAX_CHOICE_LENGTH 100

// Define the structure of a question
typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char choices[MAX_CHOICES][MAX_CHOICE_LENGTH];
    int correct_answer;
} Question;

// Define the structure of an examination
typedef struct {
    char name[100];
    int num_questions;
    Question questions[MAX_QUESTIONS];
} Examination;

// Create a new examination
Examination* create_examination(char* name, int num_questions) {
    Examination* exam = malloc(sizeof(Examination));
    strcpy(exam->name, name);
    exam->num_questions = num_questions;
    return exam;
}

// Add a question to an examination
void add_question(Examination* exam, Question* question) {
    exam->questions[exam->num_questions++] = *question;
}

// Get the question at a specific index
Question* get_question(Examination* exam, int index) {
    return &exam->questions[index];
}

// Get the correct answer for a question
int get_correct_answer(Question* question) {
    return question->correct_answer;
}

// Print the examination
void print_examination(Examination* exam) {
    printf("Examination: %s\n", exam->name);
    for (int i = 0; i < exam->num_questions; i++) {
        Question* question = get_question(exam, i);
        printf("Question %d: %s\n", i + 1, question->question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("Choice %d: %s\n", j + 1, question->choices[j]);
        }
    }
}

// Grade the examination
int grade_examination(Examination* exam) {
    int score = 0;
    for (int i = 0; i < exam->num_questions; i++) {
        Question* question = get_question(exam, i);
        int answer = question->correct_answer;
        if (answer == 1) {
            score++;
        }
    }
    return score;
}

// Main function
int main() {
    // Create a new examination
    Examination* exam = create_examination("C Online Examination", 10);

    // Add questions to the examination
    Question question1 = {"What is the output of the following code?\nint main() { printf(\"Hello, world!\n\"); }", {"Hello, world!", "Hello, world\n", "hello, world!", "hello, world\n"}, 1};
    add_question(exam, &question1);

    Question question2 = {"What is the purpose of the main function in C?", {"To declare the entry point of the program", "To define the main logic of the program", "To handle input and output", "To terminate the program"}, 1};
    add_question(exam, &question2);

    Question question3 = {"What is the difference between a pointer and a reference?", {"A pointer stores the address of a variable while a reference is an alias for a variable", "A reference stores the address of a variable while a pointer is an alias for a variable", "A pointer and a reference are the same thing", "There is no difference between a pointer and a reference"}, 1};
    add_question(exam, &question3);

    Question question4 = {"What is the output of the following code?\nint main() { int a = 10; int* ptr = &a; *ptr = 20; printf(\"%d\n\", a); }", {"10", "20", "30", "40"}, 2};
    add_question(exam, &question4);

    Question question5 = {"What is the purpose of the const keyword in C?", {"To declare a constant variable", "To declare a read-only variable", "To declare a pointer to a constant variable", "To declare a reference to a constant variable"}, 1};
    add_question(exam, &question5);

    Question question6 = {"What is the output of the following code?\nint main() { int a = 10; int& ref = a; ref++; printf(\"%d\n\", a); }", {"10", "11", "12", "13"}, 2};
    add_question(exam, &question6);

    Question question7 = {"What is the difference between a struct and a union?", {"A struct is a collection of related data while a union is a collection of unrelated data", "A union is a collection of related data while a struct is a collection of unrelated data", "A struct and a union are the same thing", "There is no difference between a struct and a union"}, 1};
    add_question(exam, &question7);

    Question question8 = {"What is the purpose of the typedef keyword in C?", {"To create a new data type", "To declare a new variable", "To define a new function", "To terminate the program"}, 1};
    add_question(exam, &question8);

    Question question9 = {"What is the output of the following code?\nint main() { typedef int myint; myint a = 10; printf(\"%d\n\", a); }", {"10", "20", "30", "40"}, 1};
    add_question(exam, &question9);

    Question question10 = {"What is the purpose of the #define preprocessor directive in C?", {"To define a preprocessor macro", "To declare a new variable", "To define a new function", "To terminate the program"}, 1};
    add_question(exam, &question10);

    // Print the examination
    print_examination(exam);

    // Grade the examination
    int score = grade_examination(exam);
    printf("Your score is %d out of 10.\n", score);

    return 0;
}