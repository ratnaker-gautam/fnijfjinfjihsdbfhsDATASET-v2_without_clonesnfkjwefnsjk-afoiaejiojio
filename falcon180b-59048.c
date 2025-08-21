//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 128
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_line(char* line, WordCount* word_counts) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        word[strcspn(word, ".,!?;")] = '\0';
        if (strlen(word) > 0) {
            word[strcspn(word, "0123456789")] = '\0';
            if (strlen(word) > 0) {
                int i = 0;
                while (i < MAX_WORD_COUNT && word_counts[i].word[0]!= '\0') {
                    i++;
                }
                if (i < MAX_WORD_COUNT) {
                    strcpy(word_counts[i].word, word);
                    word_counts[i].count = 1;
                }
            }
        }
        word = strtok(NULL, " ");
    }
}

int main() {
    FILE* file = fopen("logfile.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    WordCount word_counts[MAX_WORD_COUNT];
    memset(word_counts, 0, sizeof(word_counts));

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, word_counts);
    }

    fclose(file);

    int total_words = 0;
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
            total_words += word_counts[i].count;
        }
    }

    printf("Total words: %d\n", total_words);

    return 0;
}