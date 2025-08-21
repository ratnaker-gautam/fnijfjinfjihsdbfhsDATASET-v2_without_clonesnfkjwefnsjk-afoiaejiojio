//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1024
#define MAX_WORD_COUNT 100

struct word {
    char *text;
    size_t length;
};

void count_words(char *text, size_t length) {
    struct word *words = calloc(MAX_WORD_COUNT, sizeof(struct word));
    size_t word_count = 0;

    while (length > 0) {
        char *word = strtok(text, " ");
        if (word == NULL) {
            break;
        }

        size_t word_len = strlen(word);
        if (word_len > 0) {
            words[word_count].text = word;
            words[word_count].length = word_len;
            word_count++;
        }

        length -= word_len;
        text += word_len;
    }

    // Print the word count
    printf("Word Count: %zu\n", word_count);

    // Print the words
    for (size_t i = 0; i < word_count; i++) {
        printf("%s (%zu)\n", words[i].text, words[i].length);
    }

    free(words);
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    size_t length = strlen(text);

    count_words(text, length);

    return 0;
}