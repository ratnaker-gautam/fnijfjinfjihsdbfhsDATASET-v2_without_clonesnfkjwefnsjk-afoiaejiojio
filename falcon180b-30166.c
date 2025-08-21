//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int char_count = 0;
    int line_count = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;

        char *token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            int word_length = strlen(token);

            if (word_length > MAX_WORD_LENGTH) {
                printf("Warning: word '%s' is too long (max %d characters)\n", token, MAX_WORD_LENGTH);
            } else {
                strcpy(word, token);
                word_count++;
                char_count += word_length;
            }

            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    printf("Total number of lines: %d\n", line_count);
    printf("Total number of words: %d\n", word_count);
    printf("Total number of characters: %d\n", char_count);

    fclose(file);
    return 0;
}