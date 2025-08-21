//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_LINE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *word;
    WordCount words[26] = {0};

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        word = strtok(line, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        while (word!= NULL) {
            if (isalpha(word[0])) {
                int i = tolower(word[0]) - 'a';
                if (i >= 0 && i < 26) {
                    words[i].count++;
                }
            }
            word = strtok(NULL, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < 26; i++) {
        if (words[i].count > 0) {
            printf(" %c: %d\n", 'a' + i, words[i].count);
        }
    }

    return 0;
}