//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_USERS 100
#define MAX_USERNAME_LEN 32

typedef struct {
    char username[MAX_USERNAME_LEN];
    char password[MAX_USERNAME_LEN];
    int correct_answers;
    int total_questions;
    float score;
} User;

typedef struct {
    int question_id;
    char question[256];
    char option1[64];
    char option2[64];
    char option3[64];
    char option4[64];
    char correct_answer;
} Question;

void create_user(User *user, char *username, char *password) {
    strcpy(user->username, username);
    strcpy(user->password, password);
    user->correct_answers = 0;
    user->total_questions = 0;
    user->score = 0.0;
}

void create_question(Question *question, int question_id, char *question_text, char *option1, char *option2, char *option3, char *option4, char correct_answer) {
    question->question_id = question_id;
    strcpy(question->question, question_text);
    strcpy(question->option1, option1);
    strcpy(question->option2, option2);
    strcpy(question->option3, option3);
    strcpy(question->option4, option4);
    question->correct_answer = correct_answer;
}

void display_question(Question *question) {
    printf("Question %d: %s\n", question->question_id, question->question);
    printf("A) %s\nB) %s\nC) %s\nD) %s\n", question->option1, question->option2, question->option3, question->option4);
}

void display_result(User *user) {
    printf("User: %s\n", user->username);
    printf("Correct answers: %d\n", user->correct_answers);
    printf("Total questions: %d\n", user->total_questions);
    printf("Score: %f\n", user->score);
}

int main() {
    User users[MAX_USERS];
    Question questions[MAX_QUESTIONS];
    int i, j;

    for (i = 0; i < MAX_USERS; i++) {
        create_user(&users[i], "user1", "password1");
    }

    for (i = 0; i < MAX_QUESTIONS; i++) {
        create_question(&questions[i], i + 1, "What is the capital of France?", "Paris", "London", "Rome", "Berlin", 'A');
    }

    for (i = 0; i < MAX_USERS; i++) {
        for (j = 0; j < MAX_QUESTIONS; j++) {
            display_question(&questions[j]);
            char answer = getchar();
            if (answer == questions[j].correct_answer) {
                users[i].correct_answers++;
            }
            users[i].total_questions++;
            users[i].score = (float)users[i].correct_answers / (float)users[i].total_questions;
        }
    }

    for (i = 0; i < MAX_USERS; i++) {
        display_result(&users[i]);
    }

    return 0;
}