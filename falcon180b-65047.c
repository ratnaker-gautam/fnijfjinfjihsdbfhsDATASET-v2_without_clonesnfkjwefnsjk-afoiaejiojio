//Falcon-180B DATASET v1.0 Category: Text processing ; Style: rigorous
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

void read_file(FILE *file, char *text) {
    char c;
    int i = 0;
    while ((c = fgetc(file))!= EOF) {
        text[i++] = c;
    }
    text[i] = '\0';
}

void process_text(char *text, WordCount words[MAX_WORDS]) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int length = strlen(word);
        if (length > 0 && length <= MAX_WORD_LENGTH) {
            WordCount *current_word = &words[0];
            while (current_word->count >= MAX_WORDS - 1) {
                current_word++;
            }
            if (current_word->count == 0) {
                strcpy(current_word->word, word);
            }
            current_word->count++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char text[MAX_WORD_LENGTH * 1000];
    read_file(file, text);
    fclose(file);

    WordCount words[MAX_WORDS];
    process_text(text, words);

    printf("Word counts:\n");
    print_word_counts(words);

    return 0;
}