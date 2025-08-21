//MISTRAL-7B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define THEORY_LENGTH 200
#define KEYWORDS_COUNT 5
#define WORDS_IN_KEYWORD 3

char *keywords[KEYWORDS_COUNT] = {
    "shadowy figures",
    "mind-controlled",
    "lizard people",
    "secret societies",
    "covert operations"
};

char *conspiracy_theory() {
    int i, j, k;
    char *theory = malloc(THEORY_LENGTH * sizeof(char));
    char *words[WORDS_IN_KEYWORD];

    for (i = 0; i < KEYWORDS_COUNT; i++) {
        int file = open(keywords[i], O_RDONLY);
        char word_buf[1024];
        ssize_t bytes_read;

        if (file < 0) {
            perror("Error opening file");
            free(theory);
            return NULL;
        }

        bytes_read = read(file, word_buf, 1024);
        close(file);

        char *word = strtok(word_buf, ",\n");
        for (j = 0; j < WORDS_IN_KEYWORD; j++) {
            words[j] = word;
            word = strtok(NULL, " ,\n");
        }

        for (k = 0; k < strlen(theory); k++)
            theory[k] = ' ';

        strcpy(theory, theory + strlen(theory) + 1);
        strcat(theory, words[0]);
        strcat(theory, " ");
        strcat(theory, words[1]);
        strcat(theory, " ");
        strcat(theory, words[2]);
        strcat(theory, " ");

        for (int l = 0; l < i; l++) {
            strcat(theory, ", ");
            strcat(theory, keywords[l]);
            strcat(theory, " ");
        }

        free(words);
    }

    return theory;
}

int main() {
    srand(time(NULL));
    int i;

    for (i = 0; i < 10; i++) {
        char *theory = conspiracy_theory();
        printf("Theory %d: %s\n", i, theory);
        free(theory);
    }

    return 0;
}