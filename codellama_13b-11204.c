//Code Llama-13B DATASET v1.0 Category: Typing Speed Test ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100
#define MAX_TYPING_ERRORS 10

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void print_word(struct word w) {
    printf("%s", w.word);
}

void print_error(char c) {
    printf("Error: %c\n", c);
}

void test_typing_speed(struct word *words, int num_words) {
    int i, j, errors = 0;
    char c;
    struct word word;
    time_t start, end;
    double total_time, average_time;

    start = time(NULL);

    for (i = 0; i < num_words; i++) {
        printf("%s", words[i].word);
        fflush(stdout);
        scanf("%c", &c);
        if (c != words[i].word[0]) {
            print_error(c);
            errors++;
        }
    }

    end = time(NULL);
    total_time = difftime(end, start);
    average_time = total_time / num_words;

    printf("Total time: %.2f seconds\n", total_time);
    printf("Average time per word: %.2f seconds\n", average_time);
    printf("Number of errors: %d\n", errors);
}

int main() {
    int num_words, i;
    struct word words[MAX_NUM_WORDS];

    srand(time(NULL));

    num_words = 10 + (rand() % 90);

    for (i = 0; i < num_words; i++) {
        words[i].length = rand() % MAX_WORD_LENGTH;
        generate_word(words[i].word, words[i].length);
    }

    test_typing_speed(words, num_words);

    return 0;
}

void generate_word(char *word, int length) {
    int i, j;
    char c;

    for (i = 0; i < length; i++) {
        c = 'a' + rand() % 26;
        word[i] = c;
    }

    word[length] = '\0';
}