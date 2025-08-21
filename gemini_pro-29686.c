//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_TIME 3600

typedef struct {
    int question_id;
    char question[256];
    char options[MAX_OPTIONS][256];
    int correct_answer;
} Question;

typedef struct {
    int user_id;
    char user_name[256];
    int score;
} User;

Question questions[MAX_QUESTIONS];
User users[MAX_QUESTIONS];
int num_questions = 0;
int num_users = 0;

void load_questions() {
    FILE *fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        Question question;
        sscanf(line, "%d %s", &question.question_id, question.question);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            fscanf(fp, "%s", question.options[i]);
        }
        fscanf(fp, "%d", &question.correct_answer);
        questions[num_questions++] = question;
    }

    fclose(fp);
}

void load_users() {
    FILE *fp = fopen("users.txt", "r");
    if (fp == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        User user;
        sscanf(line, "%d %s", &user.user_id, user.user_name);
        users[num_users++] = user;
    }

    fclose(fp);
}

void start_exam(int user_id) {
    time_t start_time = time(NULL);

    // Display the instructions
    printf("Instructions:\n");
    printf("1. You have %d minutes to complete the exam.\n", MAX_TIME / 60);
    printf("2. Each question has %d options.\n", MAX_OPTIONS);
    printf("3. Only one option is correct.\n");
    printf("4. You can skip a question and come back to it later.\n");
    printf("5. Your score will be displayed at the end of the exam.\n");

    // Display the questions
    for (int i = 0; i < num_questions; i++) {
        printf("%d. %s\n", questions[i].question_id, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("(%d) %s\n", j + 1, questions[i].options[j]);
        }
        printf("\n");
    }

    // Get the user's answers
    int answers[MAX_QUESTIONS];
    for (int i = 0; i < num_questions; i++) {
        int answer;
        do {
            printf("Enter your answer for question %d (1-%d): ", questions[i].question_id, MAX_OPTIONS);
            scanf("%d", &answer);
        } while (answer < 1 || answer > MAX_OPTIONS);
        answers[i] = answer;
    }

    // Calculate the score
    int score = 0;
    for (int i = 0; i < num_questions; i++) {
        if (answers[i] == questions[i].correct_answer) {
            score++;
        }
    }

    // Display the score
    time_t end_time = time(NULL);
    int time_taken = end_time - start_time;
    printf("Your score is %d out of %d.\n", score, num_questions);
    printf("You took %d minutes to complete the exam.\n", time_taken / 60);

    // Update the user's score
    for (int i = 0; i < num_users; i++) {
        if (users[i].user_id == user_id) {
            users[i].score = score;
            break;
        }
    }
}

int main() {
    // Load the questions and users
    load_questions();
    load_users();

    // Get the user's ID
    int user_id;
    printf("Enter your user ID: ");
    scanf("%d", &user_id);

    // Start the exam
    start_exam(user_id);

    return 0;
}