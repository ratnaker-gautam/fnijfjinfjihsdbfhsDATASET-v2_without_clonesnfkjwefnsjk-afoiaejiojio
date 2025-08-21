//Falcon-180B DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *word_a = (const WordCount *)a;
    const WordCount *word_b = (const WordCount *)b;

    return strcmp(word_a->word, word_b->word);
}

void read_file(FILE *file, char *text) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            text[i] = '\0';
            i = 0;
        } else {
            text[i++] = ch;
        }
    }

    text[i] = '\0';
}

void process_text(char *text, WordCount *word_counts, int num_words) {
    char *word = strtok(text, ",.!?;:\"'");

    while (word!= NULL && num_words > 0) {
        int len = strlen(word);

        if (len > 0 && len <= MAX_WORD_LENGTH) {
            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
        }

        word = strtok(NULL, ",.!?;:\"'");
        num_words--;
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char text[1000000];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    read_file(file, text);

    fclose(file);

    process_text(text, word_counts, num_words);

    print_word_counts(word_counts, num_words);

    return 0;
}