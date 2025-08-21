//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define WORD_SIZE 50

void reverse_word(char *word) {
    int i = 0, j = strlen(word) - 1;
    char temp;

    while (i < j) {
        temp = word[i];
        word[i] = word[j];
        word[j] = temp;
        i++;
        j--;
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    char word[WORD_SIZE];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        token = strtok(line, " ");
        while (token != NULL) {
            strcpy(word, token);
            if (strcmp(word, "SHOCKED") == 0) {
                int len = strlen(word);
                for (int i = 0; i < len / 2; i++) {
                    char temp = word[i];
                    word[i] = word[len - i - 1];
                    word[len - i - 1] = temp;
                }
            }
            token = strtok(NULL, " ");
            printf("%s ", word);
        }
        printf("\n");
    }

    fclose(file);

    return 0;
}