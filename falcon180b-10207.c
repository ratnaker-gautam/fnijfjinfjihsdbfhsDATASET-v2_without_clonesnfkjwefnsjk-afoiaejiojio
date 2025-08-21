//Falcon-180B DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

void process_line(char *line, struct word_count *word_counts) {
    char *token;
    char *word = strtok(line, " ");

    while (word!= NULL) {
        if (strlen(word) > 0) {
            for (int i = 0; i < MAX_WORD_LENGTH; i++) {
                if (word_counts[i].word[0] == '\0') {
                    strcpy(word_counts[i].word, word);
                    word_counts[i].count = 1;
                    break;
                }
            }
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts(struct word_count *word_counts) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    struct word_count word_counts[MAX_WORD_LENGTH];

    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        word_counts[i].word[0] = '\0';
        word_counts[i].count = 0;
    }

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, word_counts);
    }

    fclose(file);

    print_word_counts(word_counts);

    return 0;
}