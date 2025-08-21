//MISTRAL-7B DATASET v1.0 Category: Online Examination System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_LENGTH 256

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    char answer;
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int current_question;
} Exam;

void generate_question(Question *q) {
    char temp[MAX_LENGTH];
    sprintf(temp, "What is the capital city of %s?", ("random country name here"));
    strcpy(q->question, temp);

    for (int i = 0; i < MAX_OPTIONS; i++) {
        char temp_opt[MAX_LENGTH];
        if (i == 0) {
            sprintf(temp_opt, "Paris, France");
            strcpy(q->options[i], temp_opt);
        } else {
            sprintf(temp_opt, "New York, USA");
            strcpy(q->options[i], temp_opt);
        }
    }

    q->answer = (rand() % MAX_OPTIONS);
}

int main() {
    srand(time(NULL));
    Exam exam;
    exam.current_question = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        generate_question(&exam.questions[i]);
    }

    int score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%d. %s\n", i + 1, exam.questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, exam.questions[i].options[j]);
        }
        int user_answer;
        scanf("%d", &user_answer);
        if (user_answer == exam.questions[i].answer) {
            score++;
        }
        exam.current_question++;
    }

    printf("Your score is: %d\n", score);

    return 0;
}