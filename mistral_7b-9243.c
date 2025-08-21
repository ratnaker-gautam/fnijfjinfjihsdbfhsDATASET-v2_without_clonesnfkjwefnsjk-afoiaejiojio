//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_LINE 1024
#define WORD_SIZE 50
#define FILENAME "surreal.txt"

void split_words(char *line, char words[][WORD_SIZE], int *num_words) {
    int i = 0, j = 0;
    char *token;

    *num_words = 0;

    token = strtok(line, " ,.-+");
    while (token != NULL) {
        strcpy(words[*num_words], token);
        (*num_words)++;
        token = strtok(NULL, " ,.-+");
    }
}

int main() {
    int num_words, i;
    char line[MAX_LINE], words[10][WORD_SIZE];

    FILE *file = fopen(FILENAME, "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        split_words(line, words, &num_words);

        for (i = 0; i < num_words; i++) {
            printf("%s ", words[i]);
            int len = strlen(words[i]);
            if (len % 3 == 0) {
                int j;
                for (j = 0; j < len / 3; j++) {
                    int random_index = rand() % num_words;
                    char temp[WORD_SIZE];
                    strcpy(temp, words[random_index]);
                    strcpy(words[random_index], words[i]);
                    strcpy(words[i], temp);
                }
            }
        }

        putchar('\n');
    }

    fclose(file);

    return 0;
}