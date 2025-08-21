//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: optimized
// C Online Examination System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Question structure
struct question {
    char question[256];
    char options[4][256];
    char answer[256];
};

// Exam structure
struct exam {
    char name[256];
    struct question questions[100];
    int num_questions;
    int score;
};

// Function to display a question
void display_question(struct question *q) {
    printf("Question: %s\n", q->question);
    for (int i = 0; i < 4; i++) {
        printf("Option %d: %s\n", i + 1, q->options[i]);
    }
}

// Function to check answer
int check_answer(struct question *q, char *answer) {
    if (strcmp(q->answer, answer) == 0) {
        return 1;
    }
    return 0;
}

// Function to display result
void display_result(struct exam *e) {
    printf("Result: %s\n", e->name);
    printf("Score: %d/%d\n", e->score, e->num_questions);
}

int main() {
    // Declare exam structure
    struct exam exam = {
        "C Online Examination System",
        {
            {"What is the capital of France?", {"Paris", "London", "Berlin", "Rome"}, "Paris"},
            {"What is the largest planet in our solar system?", {"Earth", "Saturn", "Jupiter", "Neptune"}, "Jupiter"},
            {"What is the smallest country in the world?", {"Vatican City", "Monaco", "Switzerland", "Nauru"}, "Nauru"},
            {"What is the largest living thing on Earth?", {"Blue Whale", "Great Barrier Reef", "Redwood Tree", "Mount Everest"}, "Great Barrier Reef"},
            {"What is the highest mountain in the world?", {"Mount Everest", "K2", "Kangchenjunga", "Mount Fuji"}, "Mount Everest"}
        },
        5,
        0
    };

    // Display exam information
    printf("Welcome to the C Online Examination System!\n");
    printf("You are taking the exam: %s\n", exam.name);
    printf("There are %d questions in total.\n", exam.num_questions);

    // Display questions
    for (int i = 0; i < exam.num_questions; i++) {
        display_question(&exam.questions[i]);
        printf("Enter your answer: ");
        char answer[256];
        scanf("%s", answer);
        exam.score += check_answer(&exam.questions[i], answer);
    }

    // Display result
    display_result(&exam);

    return 0;
}