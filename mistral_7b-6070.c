//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_WORDS 100
#define WORD_LEN 50

typedef struct Word {
    char str[WORD_LEN];
    struct Word *next;
} Word;

int main(void) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    Word *words[MAX_WORDS];
    int num_words = 0;

    fp = fopen("input.txt", "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp) != NULL) {
        char *token = strtok(line, " \t\n\r.,;:!?");
        Word *new_word = malloc(sizeof(Word));

        if (token == NULL)
            continue;

        strcpy(new_word->str, token);

        if (num_words >= MAX_WORDS) {
            fprintf(stderr, "Maximum number of words reached\n");
            break;
        }

        new_word->next = words[num_words++];
        words[num_words - 1] = new_word;

        token = strtok(NULL, " \t\n\r.,;:!?");
    }

    fclose(fp);

    // Process the words here
    for (int i = 0; i < num_words; i++) {
        if (isalpha(words[i]->str[0])) {
            printf("Word %d: %s\n", i + 1, words[i]->str);
            // Perform some operation on this word
        }
    }

    for (int i = 0; i < num_words; i++) {
        Word *temp = words[i];
        words[i] = words[i + 1];
        free(temp);
    }

    return 0;
}