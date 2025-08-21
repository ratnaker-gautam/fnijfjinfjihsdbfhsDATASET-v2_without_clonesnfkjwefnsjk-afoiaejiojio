//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 50

char words[MAX_WORDS][MAX_WORD_LEN];
int num_words = 0;

void process_line(char *line) {
    char *token = strtok(line, " \t\n");
    int i = 0;

    while (token != NULL) {
        for (i = 0; token[i] != '\0'; i++) {
            if (isalpha(token[i])) {
                token[i] = toupper(token[i]);
            }
        }

        strcpy(words[num_words], token);
        num_words++;

        token = strtok(NULL, " \t\n");
    }

    printf("-> ");
    for (i = 0; i < num_words; i++) {
        printf("%s", words[i]);
        if (i < num_words - 1) {
            printf(" %s ", (i % 3 == 0) ? ">" : "");
        }
    }
    printf("\nHappiness is: ");
    for (i = 0; i < num_words; i++) {
        printf("%s", words[i]);
        if (i < num_words - 1) {
            printf(" + ");
        }
    }
    printf(" = HAPPY DAY!\n");
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        process_line(line);
    }

    fclose(file);
    return 0;
}