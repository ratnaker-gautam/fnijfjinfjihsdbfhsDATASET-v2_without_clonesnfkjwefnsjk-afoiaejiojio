//Falcon-180B DATASET v1.0 Category: Text processing ; Style: asynchronous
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

void process_line(char* line, WordCount words[MAX_WORDS]) {
    char* word = strtok(line, " \t\r\n\f\v,.?!;");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            strncpy(words[i].word, word, MAX_WORD_LENGTH - 1);
            words[i].word[MAX_WORD_LENGTH - 1] = '\0';
            words[i].count = 1;
        }
        word = strtok(NULL, " \t\r\n\f\v,.?!;");
    }
}

void print_word_counts(WordCount words[MAX_WORDS]) {
    int i;
    for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file;
    char line[1024];
    WordCount words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        process_line(line, words);
        num_words++;
    }

    fclose(file);

    print_word_counts(words);

    return 0;
}