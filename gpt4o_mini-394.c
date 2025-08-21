//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTION 4

struct Question {
    char text[256];
    char options[MAX_OPTION][100];
    int answer;
};

struct Exam {
    struct Question questions[MAX_QUESTIONS];
    int score;
};

void initialize_exam(struct Exam *exam) {
    exam->score = 0;

    // Surrealist questions and options
    snprintf(exam->questions[0].text, sizeof(exam->questions[0].text), "If dreams are clouds, what color is reality?");
    strcpy(exam->questions[0].options[0], "A. Black");
    strcpy(exam->questions[0].options[1], "B. Blue");
    strcpy(exam->questions[0].options[2], "C. Transparent");
    strcpy(exam->questions[0].options[3], "D. Polka Dot");
    exam->questions[0].answer = 2; // Transparent

    snprintf(exam->questions[1].text, sizeof(exam->questions[1].text), "In the realm of the void, which creature sings the loudest?");
    strcpy(exam->questions[1].options[0], "A. Echo");
    strcpy(exam->questions[1].options[1], "B. Silence");
    strcpy(exam->questions[1].options[2], "C. Shadow");
    strcpy(exam->questions[1].options[3], "D. Star");
    exam->questions[1].answer = 1; // Silence

    snprintf(exam->questions[2].text, sizeof(exam->questions[2].text), "If time is but a feather, what does it mean to forget?");
    strcpy(exam->questions[2].options[0], "A. To fly away");
    strcpy(exam->questions[2].options[1], "B. To trap a breeze");
    strcpy(exam->questions[2].options[2], "C. To dance on a wire");
    strcpy(exam->questions[2].options[3], "D. To hold water");
    exam->questions[2].answer = 0; // To fly away

    snprintf(exam->questions[3].text, sizeof(exam->questions[3].text), "What lies beyond the silver horizon?");
    strcpy(exam->questions[3].options[0], "A. Yesterday's dreams");
    strcpy(exam->questions[3].options[1], "B. Tomorrow's echoes");
    strcpy(exam->questions[3].options[2], "C. The yawning void");
    strcpy(exam->questions[3].options[3], "D. A forgotten laugh");
    exam->questions[3].answer = 3; // A forgotten laugh

    snprintf(exam->questions[4].text, sizeof(exam->questions[4].text), "If the universe is a canvas, who holds the brush?");
    strcpy(exam->questions[4].options[0], "A. The chaotic artist");
    strcpy(exam->questions[4].options[1], "B. Time itself");
    strcpy(exam->questions[4].options[2], "C. Each of us");
    strcpy(exam->questions[4].options[3], "D. A wandering thought");
    exam->questions[4].answer = 2; // Each of us
}

void display_question(struct Question question) {
    printf("%s\n", question.text);
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("%s\n", question.options[i]);
    }
}

void take_exam(struct Exam *exam) {
    printf("Welcome to the Surrealist Examination of the Absurd!\n");
    printf("Answer the questions with the corresponding option number (0-3):\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        display_question(exam->questions[i]);

        int user_answer;
        printf("Your answer: ");
        scanf("%d", &user_answer);

        if (user_answer == exam->questions[i].answer) {
            printf("Correct! The universe aligns on your side.\n\n");
            exam->score++;
        } else {
            printf("Incorrect! The fabric of reality has shifted.\n\n");
        }
    }

    printf("Your final score is: %d out of %d\n", exam->score, MAX_QUESTIONS);
}

int main() {
    struct Exam my_exam;
    initialize_exam(&my_exam);
    take_exam(&my_exam);
    
    printf("As the curtain of reality falls, remember: the absurdity of existence is the canvas of life.\n");
    return 0;
}