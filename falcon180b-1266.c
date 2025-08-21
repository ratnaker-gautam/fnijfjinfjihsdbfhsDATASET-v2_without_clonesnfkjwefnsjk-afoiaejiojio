//Falcon-180B DATASET v1.0 Category: Text processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts) {
    for (int i = 0; i < 26; i++) {
        sprintf(word_counts[i].word, "a%d", i + 1);
        word_counts[i].count = 0;
    }
}

void count_words(char *line, WordCount *word_counts) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        if (isalpha(word[0])) {
            int index = tolower(word[0]) - 'a';
            if (index >= 0 && index < 26) {
                word_counts[index].count++;
            }
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[26];

    initialize_word_counts(word_counts);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int file_size = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count_words(line, word_counts);
        file_size += strlen(line);
        if (file_size >= MAX_FILE_SIZE) {
            break;
        }
    }

    fclose(file);

    print_word_counts(word_counts);

    return 0;
}