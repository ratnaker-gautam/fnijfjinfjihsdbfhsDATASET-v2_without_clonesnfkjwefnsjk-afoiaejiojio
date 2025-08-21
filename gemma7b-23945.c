//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: detailed
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
    char *word;
    int frequency;
} Word;

Word *words;

void analyze_text(char *text) {
    char *word_ptr = text;
    Word *word = words;

    while (word_ptr) {
        char word_buffer[MAX_WORDS];
        int word_length = 0;

        // Extract word
        word_ptr = strtok(word_ptr, " \t\n");
        if (word_ptr) {
            strcpy(word_buffer, word_ptr);
            word_length = strlen(word_buffer);

            // Insert word into the dictionary
            if (word == NULL) {
                words = malloc(sizeof(Word) * MAX_WORDS);
                words->word = malloc(word_length + 1);
                strcpy(words->word, word_buffer);
                words->frequency = 1;
                word = words;
            } else {
                int i = 0;
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, word_buffer) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }

                if (i == MAX_WORDS) {
                    words = realloc(words, sizeof(Word) * MAX_WORDS * 2);
                    words->word = malloc(word_length + 1);
                    strcpy(words->word, word_buffer);
                    words->frequency = 1;
                }
            }
        }
    }
}

int main() {
    char text[] = "This is a sample text with some spam words. The words are repeated several times.";

    words = malloc(sizeof(Word) * MAX_WORDS);

    analyze_text(text);

    int i = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 1) {
            printf("%s occurred %d times.\n", words[i].word, words[i].frequency);
        }
    }

    return 0;
}