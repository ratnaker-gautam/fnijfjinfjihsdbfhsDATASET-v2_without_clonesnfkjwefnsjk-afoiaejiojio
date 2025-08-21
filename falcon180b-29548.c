//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_QUESTIONS 50
#define MAX_ANSWER_LENGTH 100
#define MAX_USERNAME_LENGTH 20

typedef struct {
    char question[MAX_QUESTIONS];
    char answer[MAX_ANSWER_LENGTH];
    int correctAnswer;
} Question;

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    int score;
} User;

void generateQuestion(Question *question) {
    char *words[] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "peach", "quince", "raspberry", "strawberry", "tangerine", "watermelon", "xylophone", "yogurt", "zebra"};
    int numWords = sizeof(words) / sizeof(char *);
    int randIndex = rand() % numWords;
    strcpy(question->question, "What is your favorite ");
    strcat(question->question, words[randIndex]);
    strcat(question->question, "? ");
    strcpy(question->answer, words[randIndex]);
    question->correctAnswer = 1;
}

int main() {
    srand(time(NULL));
    User user;
    strcpy(user.username, "John Doe");
    user.score = 0;
    printf("Welcome, %s! \n", user.username);
    int numQuestions = rand() % MAX_QUESTIONS + 1;
    printf("You will be asked %d questions.\n", numQuestions);
    for (int i = 0; i < numQuestions; i++) {
        Question question;
        generateQuestion(&question);
        printf("%s\n", question.question);
        char answer[MAX_ANSWER_LENGTH];
        if (scanf("%s", answer)!= 1 || strlen(answer) > MAX_ANSWER_LENGTH) {
            printf("Invalid input. ");
            continue;
        }
        if (strcmp(answer, question.answer) == 0) {
            printf("Correct! ");
            user.score++;
        } else {
            printf("Incorrect. The correct answer is %s. ", question.answer);
        }
    }
    printf("Your final score is %d out of %d.\n", user.score, numQuestions);
    return 0;
}