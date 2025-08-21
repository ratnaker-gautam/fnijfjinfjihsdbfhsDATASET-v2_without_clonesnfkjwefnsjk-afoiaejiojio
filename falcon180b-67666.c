//Falcon-180B DATASET v1.0 Category: Text processing ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

void process_line(char *line, WordCount words[], int num_words) {
    char *word;
    char *p = line;
    while ((word = strtok(p, " "))!= NULL) {
        for (int i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (num_words == MAX_NUM_WORDS) {
            break;
        }
        if (strcmp(word, "the") == 0 || strcmp(word, "a") == 0 || strcmp(word, "an") == 0) {
            continue;
        }
        if (num_words == MAX_NUM_WORDS - 1) {
            words[num_words].word = strdup(word);
            words[num_words].count = 1;
            num_words++;
        }
    }
}

void print_word_counts(WordCount words[], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, words, num_words);
    }

    fclose(file);

    print_word_counts(words, num_words);

    return 0;
}