//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10
#define MAX_TIME 60

int main() {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words;
    int i, j, k, correct_words = 0, incorrect_words = 0, total_words = 0;
    int time_left;
    int start_time, end_time;
    double wpm;
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int word_length;

    // Open the file containing the words
    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // Read the words from the file
    num_words = 0;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        words[num_words][0] = '\0';
        word_length = strlen(line);
        if (word_length > MAX_WORD_LENGTH) {
            word_length = MAX_WORD_LENGTH;
        }
        strncat(words[num_words], line, word_length);
        num_words++;
    }
    fclose(fp);

    srand(time(NULL));
    for (i = 0; i < num_words; i++) {
        j = rand() % num_words;
        k = rand() % MAX_WORD_LENGTH;
        strncpy(words[i], words[j] + k, MAX_WORD_LENGTH);
    }

    // Start the test
    start_time = time(NULL);
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
        fflush(stdout);
        if (fgets(line, MAX_WORD_LENGTH, stdin) == NULL) {
            printf("\nError reading input\n");
            exit(1);
        }
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, words[i]) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }
        total_words++;
    }
    end_time = time(NULL);

    // Calculate the WPM
    time_left = MAX_TIME - (end_time - start_time);
    if (time_left < 0) {
        time_left = 0;
    }
    wpm = (double)total_words / (double)time_left * 60;

    // Print the results
    printf("\nResults:\n");
    printf("Correct words: %d\n", correct_words);
    printf("Incorrect words: %d\n", incorrect_words);
    printf("Total words: %d\n", total_words);
    printf("Words per minute: %.2f\n", wpm);

    return 0;
}