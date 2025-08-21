//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_QUESTIONS 10
#define MAX_WORD_LENGTH 50
#define TIME_LIMIT 60

typedef struct Question {
    char question[MAX_WORD_LENGTH];
    char answer[MAX_WORD_LENGTH];
} Question;

void print_question(Question q) {
    printf("%s\n", q.question);
}

int check_answer(Question q, char user_answer[MAX_WORD_LENGTH]) {
    return strcmp(q.answer, user_answer) == 0;
}

void generate_random_question() {
    Question questions[NUM_QUESTIONS];
    char user_answer[MAX_WORD_LENGTH];
    int score = 0, i, time_left = TIME_LIMIT;
    srand(time(NULL));

    for (i = 0; i < NUM_QUESTIONS; i++) {
        printf("\nQuestion %d:\n", i + 1);
        // Generate a random question and answer
        strcpy(questions[i].question, "Which element has the atomic number 1?");
        strcpy(questions[i].answer, "Hydrogen");
        // Print the question
        print_question(questions[i]);
        // Get user answer
        scanf("%s", user_answer);
        // Check user answer
        if (check_answer(questions[i], user_answer)) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. The answer was: %s\n", questions[i].answer);
        }
        // Deduct time for each question
        time_left -= 5;
        printf("Time left: %d seconds\n", time_left);
        if (time_left <= 0) {
            printf("Time's up! Your final score is: %d\n", score);
            break;
        }
    }
}

int main() {
    generate_random_question();
    return 0;
}