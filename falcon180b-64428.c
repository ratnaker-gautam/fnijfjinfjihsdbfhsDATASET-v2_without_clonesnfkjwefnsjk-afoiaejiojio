//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void load_words(struct word words[]) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words file\n");
        exit(1);
    }

    int word_count = 0;
    while (fscanf(file, "%s", words[word_count].word)!= EOF) {
        words[word_count].length = strlen(words[word_count].word);
        word_count++;
    }

    fclose(file);
}

int main() {
    srand(time(NULL));

    struct word words[MAX_WORDS];
    load_words(words);

    int score = 0;
    int word_count = 0;
    int current_word = rand() % MAX_WORDS;

    char input_buffer[MAX_WORD_LENGTH];
    int input_length = 0;

    while (1) {
        printf("Type the word '%s' (%d letters): ", words[current_word].word, words[current_word].length);
        fflush(stdout);

        int c;
        while ((c = getchar())!= '\n' && input_length < words[current_word].length) {
            if (isalpha(c)) {
                input_buffer[input_length++] = tolower(c);
            }
        }

        input_buffer[input_length] = '\0';

        if (strcmp(input_buffer, words[current_word].word) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect.\n");
        }

        word_count++;
        if (word_count >= MAX_WORDS) {
            printf("Test complete.\n");
            printf("Final score: %d out of %d\n", score, word_count);
            break;
        }

        current_word = rand() % MAX_WORDS;
    }

    return 0;
}