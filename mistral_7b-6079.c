//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_WORDS 50

typedef struct {
    char question[MAX_WORDS];
    char options[MAX_OPTIONS][MAX_WORDS];
    char answer[MAX_WORDS];
} Question;

Question questions[MAX_QUESTIONS] = {
    {
        "Which element has the symbol H and is known as hydrogen?",
        {"Helium", "Helium-3", "Hydrogen", "Helium-4"},
        "Hydrogen"
    },
    // Add more questions here...
};

int main() {
    int score = 0;
    int question_number = 0;
    char user_answer[MAX_WORDS];

    while (question_number < MAX_QUESTIONS) {
        printf("\nQuestion %d:\n%s\n", question_number + 1, questions[question_number].question);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            printf("%d. %s\n", i + 1, questions[question_number].options[i]);
        }

        scanf("%s", user_answer);
        for (int i = 0; i < strlen(questions[question_number].answer); i++) {
            user_answer[i] = tolower(user_answer[i]);
        }

        int correct_answer = 0;
        for (int i = 0; i < MAX_OPTIONS; i++) {
            for (int j = 0; j < strlen(questions[question_number].answer); j++) {
                if (strchr(questions[question_number].answer, questions[question_number].answer[j]) &&
                    strcmp(questions[question_number].options[i], user_answer) &&
                    strchr(questions[question_number].options[i], questions[question_number].answer[j])) {
                    correct_answer = i + 1;
                    break;
                }
            }
            if (correct_answer) break;
        }

        if (correct_answer) {
            printf("Correct! Your score is now %d.\n", ++score);
        } else {
            printf("Sorry, that's incorrect. The correct answer is %d. Your score remains %d.\n", correct_answer, score);
        }

        question_number++;
    }

    printf("\nQuiz completed! Your final score is %d.\n", score);

    return 0;
}