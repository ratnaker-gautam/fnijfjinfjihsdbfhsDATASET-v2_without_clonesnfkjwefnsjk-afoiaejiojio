//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SENTENCES 100
#define MAX_SENTENCE_LENGTH 100

char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
int sentence_lengths[MAX_SENTENCES];
int num_sentences;

void load_sentences() {
    FILE *fp = fopen("sentences.txt", "r");
    if (fp == NULL) {
        perror("Error opening sentences.txt");
        exit(1);
    }

    num_sentences = 0;
    while (fgets(sentences[num_sentences], MAX_SENTENCE_LENGTH, fp)) {
        sentence_lengths[num_sentences] = strlen(sentences[num_sentences]);
        num_sentences++;
    }

    fclose(fp);
}

int main() {
    char input[MAX_SENTENCE_LENGTH];
    int i, j, correct, errors;
    double start_time, end_time, elapsed_time;
    int num_words, num_characters;

    load_sentences();

    printf("Welcome to the Typing Speed Test!\n");
    printf("Instructions: Type the following sentences as accurately and quickly as possible.\n");
    printf("Press enter when you are ready to begin.\n");
    getchar();

    start_time = time(NULL);

    for (i = 0; i < num_sentences; i++) {
        printf("%s", sentences[i]);
        fflush(stdout);

        scanf(" %[^\n]", input);

        correct = 0;
        errors = 0;
        for (j = 0; j < sentence_lengths[i]; j++) {
            if (input[j] == sentences[i][j]) {
                correct++;
            } else {
                errors++;
            }
        }

        num_words = sentence_lengths[i] / 5;
        num_characters = sentence_lengths[i];
        elapsed_time = time(NULL) - start_time;

        printf("Net WPM: %.2f\n", (correct / 5.0) * (60.0 / elapsed_time));
        printf("Gross WPM: %.2f\n", (num_words / elapsed_time) * 60.0);
        printf("Accuracy: %.2f%%\n", (correct / (double)(num_characters)) * 100.0);
        printf("Errors: %d\n\n", errors);
    }

    end_time = time(NULL);
    elapsed_time = end_time - start_time;

    printf("Total time: %.2f seconds\n", elapsed_time);
    printf("Average net WPM: %.2f\n", (correct / 5.0) * (60.0 / elapsed_time));
    printf("Average gross WPM: %.2f\n", (num_words / elapsed_time) * 60.0);
    printf("Average accuracy: %.2f%%\n", (correct / (double)(num_characters)) * 100.0);
    printf("Total errors: %d\n", errors);

    return 0;
}