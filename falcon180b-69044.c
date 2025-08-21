//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Please provide a file name.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[26] = { 0 }; // Initialize all counts to zero
    int total_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        total_words += count_words(line, word_counts);
    }

    fclose(file);

    printf("Total words: %d\n", total_words);

    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %d\n", 'a' + i, word_counts[i].count);
        }
    }

    return 0;
}

int count_words(char *line, WordCount *word_counts) {
    int words = 0;
    char *word = strtok(line, ",.!?;:\"'()[]{}<>");

    while (word!= NULL) {
        int len = strlen(word);
        if (len > MAX_WORD_LENGTH) {
            len = MAX_WORD_LENGTH;
        }

        int index = tolower(word[0]) - 'a';
        if (index >= 0 && index < 26) {
            word_counts[index].count++;
        }

        words++;
        word = strtok(NULL, ",.!?;:\"'()[]{}<>");
    }

    return words;
}