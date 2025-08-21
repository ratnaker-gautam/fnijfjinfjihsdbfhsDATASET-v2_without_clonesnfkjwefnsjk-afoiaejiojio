//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_LEN 100

// Structure to hold questions and answers
typedef struct {
    char question[MAX_LEN];
    char answer[MAX_LEN];
} ElementQuiz;

void displayIntro() {
    printf("-------------------------------------------------\n");
    printf("        Sherlock Holmes' Periodic Table Quiz     \n");
    printf("       Test your knowledge about chemical elements\n");
    printf("-------------------------------------------------\n\n");
}

void askQuestions(ElementQuiz quizzes[], int num) {
    char userAnswer[MAX_LEN];
    int score = 0;

    for (int i = 0; i < num; i++) {
        printf("Question %d: %s\n", i + 1, quizzes[i].question);
        printf("Your answer: ");
        fgets(userAnswer, MAX_LEN, stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0;  // Remove newline character

        if (strcasecmp(userAnswer, quizzes[i].answer) == 0) {
            printf("Correct! Well done, dear Watson.\n\n");
            score++;
        } else {
            printf("Alas! The correct answer was: %s\n\n", quizzes[i].answer);
        }
    }

    printf("You have scored %d out of %d.\n", score, num);
    if (score == num) {
        printf("Elementary, my dear Watson! You are a master chemist!\n");
    } else if (score > num / 2) {
        printf("Quite good! But there still lies room for improvement.\n");
    } else {
        printf("It seems you have much to learn, my friend.\n");
    }
}

int main() {
    ElementQuiz quizzes[MAX_QUESTIONS] = {
        {"What is the chemical symbol for Gold?", "Au"},
        {"What is the atomic number of Oxygen?", "8"},
        {"Which element has the symbol 'Fe'?", "Iron"},
        {"What is the chemical symbol for water?", "H2O"},
        {"What gas do plants absorb from the atmosphere?", "Carbon Dioxide"}
    };

    displayIntro();
    askQuestions(quizzes, MAX_QUESTIONS);

    printf("Thank you for participating, dear detective!\n");
    printf("Until we meet again, stay inquisitive!\n");

    return 0;
}