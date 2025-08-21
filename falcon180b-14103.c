//Falcon-180B DATASET v1.0 Category: Text processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORDS 100

struct Word {
    char word[MAX_LINE_SIZE];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *word;
    struct Word words[MAX_WORDS];
    int num_words = 0;
    int i = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        word = strtok(line, " ");

        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                exit(1);
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 1;

            num_words++;

            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }

    return 0;
}