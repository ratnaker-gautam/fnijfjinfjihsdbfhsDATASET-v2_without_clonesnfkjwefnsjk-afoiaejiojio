//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define MAX_QUESTIONS 100
#define MAX_ANSWER_LENGTH 100
#define MAX_USER_LENGTH 50

typedef struct {
    char question[MAX_QUESTIONS];
    char answers[4][MAX_ANSWER_LENGTH];
    int correct_answer;
} Question;

typedef struct {
    char name[MAX_USER_LENGTH];
    int score;
} User;

void generate_question(Question* question) {
    int i;
    for (i = 0; i < 4; i++) {
        strcpy(question->answers[i], "????");
    }
    question->correct_answer = rand() % 4;
    strcpy(question->answers[question->correct_answer], "Correct!");
}

int main() {
    int num_questions, num_users;
    scanf("%d", &num_questions);
    scanf("%d", &num_users);

    Question questions[num_questions];
    User users[num_users];

    srand(time(NULL));

    int i, j;
    for (i = 0; i < num_questions; i++) {
        generate_question(&questions[i]);
    }

    for (i = 0; i < num_users; i++) {
        printf("Enter name for user %d: ", i+1);
        scanf("%s", users[i].name);
        users[i].score = 0;
    }

    int correct_answers = 0;

    for (i = 0; i < num_questions; i++) {
        int max_attempts = 4;
        int attempts = 0;
        while (attempts < max_attempts) {
            int user_id;
            printf("Question %d: %s\n", i+1, questions[i].question);
            printf("Enter your answer: ");
            scanf("%s", users[0].name);

            if (strcmp(users[0].name, "exit") == 0) {
                return 0;
            }

            int answer_index = rand() % 4;
            printf("Your answer: %s\n", users[0].name);
            if (strcmp(users[0].name, questions[i].answers[answer_index]) == 0) {
                correct_answers++;
            }
            attempts++;
        }
    }

    printf("You got %d out of %d correct.\n", correct_answers, num_questions);

    return 0;
}