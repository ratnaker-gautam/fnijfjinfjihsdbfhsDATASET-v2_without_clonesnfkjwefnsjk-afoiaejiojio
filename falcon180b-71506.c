//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

int main(int argc, char *argv[]) {
    FILE *file = NULL;
    char filename[MAX_LINE_LENGTH];
    char line[MAX_LINE_LENGTH];
    int total_words = 0;
    int total_chars = 0;
    int current_word_length = 0;
    int current_line_length = 0;

    printf("Enter filename: ");
    fgets(filename, MAX_LINE_LENGTH, stdin);

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        current_line_length = strlen(line);
        if (current_line_length > MAX_LINE_LENGTH) {
            printf("Line too long.\n");
            fclose(file);
            return 1;
        }

        total_chars += current_line_length;

        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            current_word_length = strlen(word);
            if (current_word_length > MAX_WORD_LENGTH) {
                printf("Word too long.\n");
                fclose(file);
                return 1;
            }

            total_words++;
            total_chars += current_word_length;

            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    printf("Total words: %d\n", total_words);
    printf("Total characters: %d\n", total_chars);

    return 0;
}