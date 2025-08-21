//Falcon-180B DATASET v1.0 Category: File handling ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_FILE_NAME_LENGTH 256

typedef struct {
    char *filename;
    FILE *file;
} File;

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char **argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(1);
    }

    File file = {
       .filename = argv[1],
       .file = fopen(argv[1], "r")
    };

    if (file.file == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_WORD_LENGTH];
    int num_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, file.file)!= NULL) {
        char *word = strtok(line, " \t\r\n\f\v\"");
        while (word!= NULL) {
            if (num_words >= MAX_WORD_LENGTH) {
                fprintf(stderr, "Error: Too many words in file\n");
                exit(1);
            }

            WordCount *wc = &words[num_words++];
            wc->word = strdup(word);
            wc->count = 1;

            word = strtok(NULL, " \t\r\n\f\v\"");
        }
    }

    fclose(file.file);

    for (int i = 0; i < num_words; i++) {
        WordCount *wc = &words[i];
        printf("%s: %d\n", wc->word, wc->count);
        free(wc->word);
    }

    return 0;
}