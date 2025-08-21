//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(FILE *file, char *buffer) {
    int ch;

    while ((ch = fgetc(file))!= EOF) {
        if (strlen(buffer) >= MAX_LINE_LENGTH - 1) {
            strcat(buffer, "\n");
            printf("%s", buffer);
            memset(buffer, 0, strlen(buffer));
        }
        strcat(buffer, (char) ch);
    }
}

void count_words(char *line, WordCount *word_counts) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (word[i] == '\0') {
                word[i] = '\0';
                break;
            }
        }
        word_counts[i].word = strdup(word);
        word_counts[i].count++;
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount *word_counts) {
    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_counts[i].word!= NULL) {
            printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char buffer[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_LENGTH];

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    memset(word_counts, 0, sizeof(WordCount) * MAX_WORD_LENGTH);

    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        count_words(buffer, word_counts);
    }

    fclose(file);

    print_word_counts(word_counts);

    return 0;
}