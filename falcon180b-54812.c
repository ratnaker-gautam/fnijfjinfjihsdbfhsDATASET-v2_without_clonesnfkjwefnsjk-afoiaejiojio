//Falcon-180B DATASET v1.0 Category: File handling ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

int main() {
    FILE *file;
    char filename[MAX_LINE_LENGTH];
    printf("Enter a filename: ");
    fgets(filename, MAX_LINE_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int letter_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                letter_count++;
            }
        }

        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            word[strcspn(word, "\n")] = '\0';

            if (strlen(word) > MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                exit(1);
            }

            word_count++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    printf("Total words: %d\n", word_count);
    printf("Total letters: %d\n", letter_count);

    fclose(file);
    return 0;
}