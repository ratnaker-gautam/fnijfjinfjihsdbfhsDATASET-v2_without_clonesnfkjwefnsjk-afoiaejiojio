//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100
#define MAX_TIME 60

typedef struct {
    char *word;
    int length;
    int errors;
    int correct;
    int wpm;
} Result;

Result results[MAX_LEN];
int num_results = 0;

void prompt_user(char *str) {
    printf("Type the following sentence as quickly and accurately as possible:\n\n%s\n\n", str);
}

int get_user_input(char *str) {
    int len = strlen(str);
    char input[MAX_LEN];
    int errors = 0;
    int correct = 0;
    int i;

    printf("Type your response here:\n");
    fgets(input, MAX_LEN, stdin);

    for (i = 0; i < len; i++) {
        if (input[i] != str[i]) {
            errors++;
        } else {
            correct++;
        }
    }

    return errors;
}

void calculate_wpm(Result *result) {
    double time = MAX_TIME;
    double chars = result->length;
    double wpm = (chars / 5) * (60 / time);

    result->wpm = wpm;
}

void display_results() {
    int i;

    printf("Your results:\n\n");

    for (i = 0; i < num_results; i++) {
        printf("Word: %s\n", results[i].word);
        printf("Length: %d\n", results[i].length);
        printf("Errors: %d\n", results[i].errors);
        printf("Correct: %d\n", results[i].correct);
        printf("WPM: %d\n\n", results[i].wpm);
    }
}

int main() {
    int i;
    char *words[] = {"The", "quick", "brown", "fox", "jumps", "over", "the", "lazy", "dog"};
    int num_words = sizeof(words) / sizeof(char *);

    srand(time(NULL));

    for (i = 0; i < num_words; i++) {
        int index = rand() % num_words;
        char *word = words[index];
        int errors = get_user_input(word);

        Result result;
        result.word = word;
        result.length = strlen(word);
        result.errors = errors;
        result.correct = result.length - errors;
        calculate_wpm(&result);

        results[num_results++] = result;
    }

    display_results();

    return 0;
}