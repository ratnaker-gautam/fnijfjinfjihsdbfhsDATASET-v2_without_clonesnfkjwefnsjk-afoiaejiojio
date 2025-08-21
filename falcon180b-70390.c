//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char* text;
    int length;
} Word;

int main() {
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int wordCount = 0;
        Word words[MAX_WORD_LENGTH];

        char* token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            if (wordCount >= MAX_WORD_LENGTH) {
                printf("Error: Line contains too many words.\n");
                return 1;
            }

            int length = strlen(token);
            if (length >= MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                return 1;
            }

            words[wordCount].text = token;
            words[wordCount].length = length;

            wordCount++;

            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }

        for (int i = 0; i < wordCount; i++) {
            printf("%s (%d)\n", words[i].text, words[i].length);
        }
    }

    fclose(file);
    return 0;
}