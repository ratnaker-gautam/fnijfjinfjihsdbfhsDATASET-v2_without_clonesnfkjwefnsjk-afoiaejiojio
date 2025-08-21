//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;
int current_word;

void load_words() {
    FILE *file;
    char line[MAX_WORD_LENGTH];

    file = fopen("words.txt", "r");

    if (file == NULL) {
        printf("Error loading words\n");
        exit(1);
    }

    num_words = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        strcpy(words[num_words], line);
        num_words++;
    }

    fclose(file);
}

void start_test() {
    char input[MAX_WORD_LENGTH];
    int correct = 0;
    int incorrect = 0;
    int total = 0;
    int score = 0;
    int wpm = 0;
    clock_t start_time, end_time;

    printf("Sherlock Holmes Typing Speed Test\n");
    printf("---------------------------------\n");

    start_time = clock();

    while (current_word < num_words) {
        printf("Word %d: ", current_word + 1);
        fgets(input, MAX_WORD_LENGTH, stdin);

        if (strcmp(input, words[current_word]) == 0) {
            correct++;
        } else {
            incorrect++;
        }

        total++;

        current_word++;
    }

    end_time = clock();

    wpm = (total - incorrect) * 60 / (end_time - start_time);

    printf("\nResults:\n");
    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", incorrect);
    printf("Total: %d\n", total);
    printf("Words per minute: %d\n", wpm);

    if (wpm >= 60) {
        score = 5;
    } else if (wpm >= 40) {
        score = 4;
    } else if (wpm >= 20) {
        score = 3;
    } else if (wpm >= 10) {
        score = 2;
    } else {
        score = 1;
    }

    printf("Score: %d out of 5\n", score);
}

int main() {
    load_words();
    start_test();

    return 0;
}