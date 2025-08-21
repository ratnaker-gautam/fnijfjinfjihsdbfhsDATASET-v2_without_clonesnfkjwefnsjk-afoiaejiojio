//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int answer; // Index of the correct option (0-based)
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int question_count;
} Exam;

void initialize_exam(Exam *exam) {
    exam->question_count = 0; // Initialize question count to zero
}

void add_question(Exam *exam, const char *question_text, const char options[][MAX_LENGTH], int correct_option) {
    if (exam->question_count >= MAX_QUESTIONS) {
        printf("Cannot add more questions, limit reached.\n");
        return;
    }
    strcpy(exam->questions[exam->question_count].question, question_text);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        strcpy(exam->questions[exam->question_count].options[i], options[i]);
    }
    exam->questions[exam->question_count].answer = correct_option;
    exam->question_count++;
}

void conduct_exam(Exam *exam) {
    int score = 0;
    for (int i = 0; i < exam->question_count; i++) {
        printf("Question %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            if (strlen(exam->questions[i].options[j]) > 0) {
                printf("  %c) %s\n", 'A' + j, exam->questions[i].options[j]);
            }
        }
        char user_answer;
        printf("Your answer (A, B, C, D, E): ");
        scanf(" %c", &user_answer);
        int answer_index = user_answer - 'A'; // Convert 'A'-'E' to index 0-4
        if (answer_index == exam->questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %c) %s\n", 'A' + exam->questions[i].answer, exam->questions[i].options[exam->questions[i].answer]);
        }
        printf("\n");
    }
    printf("You scored %d out of %d\n", score, exam->question_count);
}

void display_exam(Exam *exam) {
    printf("Exam Questions:\n");
    for (int i = 0; i < exam->question_count; i++) {
        printf("%d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            if (strlen(exam->questions[i].options[j]) > 0) {
                printf("  %c) %s\n", 'A' + j, exam->questions[i].options[j]);
            }
        }
        printf("Correct answer: %c) %s\n\n", 'A' + exam->questions[i].answer, exam->questions[i].options[exam->questions[i].answer]);
    }
}

int main() {
    Exam exam;
    initialize_exam(&exam);

    // Sample questions and options
    const char options1[MAX_OPTIONS][MAX_LENGTH] = {"C", "C++", "Java", "Python", "JavaScript"};
    add_question(&exam, "Which of the following is not a programming language?", options1, 0);
    
    const char options2[MAX_OPTIONS][MAX_LENGTH] = {"192.168.1.1", "255.255.255.0", "localhost", "8.8.8.8", "None of these"};
    add_question(&exam, "Which of the following is an IP address?", options2, 0);

    const char options3[MAX_OPTIONS][MAX_LENGTH] = {"HTML", "CSS", "JavaScript", "PHP", "None of these"};
    add_question(&exam, "Which of the following is used for styling web pages?", options3, 1);

    printf("Welcome to the Online Examination System!\n");
    conduct_exam(&exam);
    
    // Optional: Display the exam questions and answers
    display_exam(&exam);

    return 0;
}