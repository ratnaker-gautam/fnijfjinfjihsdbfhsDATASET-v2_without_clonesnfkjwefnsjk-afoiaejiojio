//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_FILENAME_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int find_word(WordCount *list, int wCount, const char *word) {
    for (int i = 0; i < wCount; i++) {
        if (strcmp(list[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(WordCount *list, int *wCount, const char *word) {
    int index = find_word(list, *wCount, word);
    if (index != -1) {
        list[index].count++;
    } else {
        if (*wCount < MAX_WORDS) {
            strcpy(list[*wCount].word, word);
            list[*wCount].count = 1;
            (*wCount)++;
        } else {
            fprintf(stderr, "Max word limit reached!\n");
        }
    }
}

void display_word_counts(WordCount *list, int count) {
    printf("In the ruins of the world where silence reigns, these words survived:\n");
    for (int i = 0; i < count; i++) {
        printf("'%s': %d\n", list[i].word, list[i].count);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "In the distant echoes of a forgotten society, could not open file: %s\n", filename);
        return;
    }

    WordCount wordList[MAX_WORDS] = {0};
    int wordCount = 0;
    char buffer[MAX_WORD_LENGTH];

    while (fscanf(file, "%49s", buffer) == 1) {
        trim_newline(buffer);
        add_word(wordList, &wordCount, buffer);
    }
    
    fclose(file);
    display_word_counts(wordList, wordCount);
}

int main() {
    char filename[MAX_FILENAME_LENGTH];

    printf("In this desolate wasteland, if you seek knowledge, enter the filename:\n");
    fgets(filename, MAX_FILENAME_LENGTH, stdin);
    trim_newline(filename);
    
    process_file(filename);

    printf("As the sun sets over the remnants of civilization, your journey to find word counts concludes.\n");
    return 0;
}