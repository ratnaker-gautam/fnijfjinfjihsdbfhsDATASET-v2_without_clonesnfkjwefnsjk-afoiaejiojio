//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct Word {
    char *word;
    int count;
} Word;

void count_words(char *line, Word *words, int capacity) {
    int num_words = 0;
    int i = 0;
    int position = 0;
    Word temp_word;

    while (line[i] != '\0') {
        if (isspace(line[i])) {
            if (num_words > 0) {
                temp_word.word = malloc((position - (num_words > 1 ? position - 1 : 0)) * sizeof(char));
                strncpy(temp_word.word, line + position - num_words, (position - (num_words > 1 ? position - 1 : 0)));
                temp_word.count = words[num_words - 1].count + 1;

                if (num_words < capacity) {
                    words[num_words] = temp_word;
                } else {
                    free(temp_word.word);
                    i--;
                    break;
                }

                num_words++;
                position = i + 1;
            }
        } else {
            i++;
            position++;
        }
    }

    if (num_words > 0) {
        temp_word.word = malloc((position - (num_words > 1 ? position - 1 : 0)) * sizeof(char));
        strncpy(temp_word.word, line + position - num_words, (position - (num_words > 1 ? position - 1 : 0)));
        temp_word.count = 1;

        if (num_words < capacity) {
            words[num_words] = temp_word;
            num_words++;
        }
    }
}

int main() {
    char line[1024];
    Word words[100];
    int capacity = sizeof(words) / sizeof(Word);

    while (fgets(line, sizeof(line), stdin) != NULL) {
        count_words(line, words, capacity);
    }

    for (int i = 0; i < capacity; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
            free(words[i].word);
        }
    }

    return 0;
}