//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 5
#define MAX_STUDENTS 100

// structure to store a question
typedef struct {
    char question[100];
    char options[MAX_ANSWERS][100];
    char correct_answer[100];
} question_t;

// structure to store a student's answers
typedef struct {
    char student_name[100];
    int score;
    char answers[MAX_QUESTIONS][100];
} student_t;

// function to generate a random question
void generate_question(question_t* question) {
    // generate a random number between 1 and 100
    int num = rand() % 100 + 1;

    // generate the question
    sprintf(question->question, "What is the %dth prime number?", num);

    // generate the correct answer
    int prime_number = get_prime_number(num);
    sprintf(question->correct_answer, "%d", prime_number);

    // generate the options
    for (int i = 0; i < MAX_ANSWERS; i++) {
        int option = rand() % 100 + 1;
        sprintf(question->options[i], "%d", option);
    }
}

// function to get the prime number
int get_prime_number(int num) {
    int prime_number = num;
    for (int i = 2; i < num; i++) {
        if (num % i == 0) {
            prime_number = num + 1;
            break;
        }
    }
    return prime_number;
}

// function to check the answers
int check_answers(student_t* students, int num_students, question_t* questions, int num_questions) {
    int correct_answers = 0;
    for (int i = 0; i < num_students; i++) {
        for (int j = 0; j < num_questions; j++) {
            if (strcmp(students[i].answers[j], questions[j].correct_answer) == 0) {
                correct_answers++;
            }
        }
    }
    return correct_answers;
}

int main() {
    // generate the questions
    question_t questions[MAX_QUESTIONS];
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        generate_question(&questions[i]);
    }

    // generate the students
    student_t students[MAX_STUDENTS];
    for (int i = 0; i < MAX_STUDENTS; i++) {
        sprintf(students[i].student_name, "Student %d", i + 1);
        students[i].score = 0;
        for (int j = 0; j < MAX_QUESTIONS; j++) {
            // generate a random answer
            int answer = rand() % MAX_ANSWERS;
            strcpy(students[i].answers[j], questions[j].options[answer]);
        }
    }

    // check the answers
    int correct_answers = check_answers(students, MAX_STUDENTS, questions, MAX_QUESTIONS);
    printf("Correct answers: %d\n", correct_answers);

    // print the results
    for (int i = 0; i < MAX_STUDENTS; i++) {
        printf("Student %s: %d/%d\n", students[i].student_name, students[i].score, MAX_QUESTIONS);
    }

    return 0;
}