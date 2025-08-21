//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_random_word(char *word, int length) {
    const char letters[] = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < length; i++) {
        int random_index = rand() % strlen(letters);
        word[i] = letters[random_index];
    }
    word[length] = '\0';
}

int main() {
    srand(time(NULL));

    struct word *words = malloc(MAX_WORDS * sizeof(struct word));
    int num_words = 0;

    // Generate random words
    while (num_words < MAX_WORDS) {
        char word[MAX_WORD_LENGTH];
        int length = rand() % MAX_WORD_LENGTH + 1;
        generate_random_word(word, length);

        int is_unique = 1;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                is_unique = 0;
                break;
            }
        }

        if (is_unique) {
            strcpy(words[num_words].word, word);
            words[num_words].length = length;
            num_words++;
        }
    }

    // Sort words by length
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[i].length > words[j].length) {
                char temp_word[MAX_WORD_LENGTH];
                int temp_length = words[i].length;

                strcpy(temp_word, words[i].word);
                strcpy(words[i].word, words[j].word);
                strcpy(words[j].word, temp_word);

                words[i].length = words[j].length;
                words[j].length = temp_length;
            }
        }
    }

    // Print words
    for (int i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }

    free(words);

    return 0;
}