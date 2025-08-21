//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MIN_WPM 20
#define MAX_WPM 150

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int length;
} Word;

void generate_words(Word words[]) {
    const char * const dictionary[] = {
        "apple", "banana", "cherry", "date", "elderberry", "fig", "grape",
        "honeydew", "kiwi", "lemon", "mango", "nectarine", "orange", "pear",
        "quince", "raspberry", "strawberry", "tangerine", "watermelon",
        "xylophone", "yacht", "zebra"
    };

    int i, j;
    for (i = 0; i < MAX_WORDS; i++) {
        do {
            j = rand() % sizeof(dictionary) / sizeof(dictionary[0]);
        } while (strlen(dictionary[j]) > MAX_WORD_LENGTH);

        strcpy(words[i].word, dictionary[j]);
        words[i].length = strlen(words[i].word);
    }
}

int main() {
    Word words[MAX_WORDS];
    int num_words, correct_words = 0, incorrect_words = 0, ignored_words = 0;
    int wpm = 0, cpm = 0, accuracy = 0;
    int elapsed_seconds, elapsed_minutes;
    int i, j, k, l;
    char input[MAX_WORD_LENGTH + 1];
    time_t start_time, end_time;

    srand(time(NULL));
    generate_words(words);
    num_words = rand() % MAX_WORDS + 1;

    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be typing %d words.\n\n", num_words);

    time(&start_time);
    for (i = 0; i < num_words; i++) {
        printf("Word %d: ", i + 1);
        fflush(stdout);
        if (fgets(input, MAX_WORD_LENGTH + 1, stdin) == NULL) {
            printf("Error reading input.\n");
            exit(EXIT_FAILURE);
        }
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == words[i].length) {
            for (j = 0; j < words[i].length; j++) {
                if (tolower(input[j])!= tolower(words[i].word[j])) {
                    incorrect_words++;
                    break;
                }
            }
        } else {
            incorrect_words++;
        }

        if (incorrect_words == MAX_WORD_LENGTH) {
            printf("You have reached the maximum number of incorrect words.\n");
            break;
        }
    }

    time(&end_time);
    elapsed_seconds = difftime(end_time, start_time);
    elapsed_minutes = elapsed_seconds / 60;

    printf("\nTest complete.\n");
    printf("You typed %d words correctly, %d words incorrectly, and ignored %d words.\n",
           correct_words, incorrect_words, ignored_words);
    printf("Your typing speed is %d words per minute (WPM) or %d characters per minute (CPM).\n",
           wpm, cpm);
    printf("Your accuracy is %d%%.\n", accuracy);

    return 0;
}