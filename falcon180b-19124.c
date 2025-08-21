//Falcon-180B DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int count = 0;
    struct word_count words[MAX_WORDS];

    file = fopen("text_file.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *token = strtok(line, " ");

        while (token!= NULL) {
            strcpy(word, token);

            int i = 0;
            while (i < count && strcmp(words[i].word, word)!= 0) {
                i++;
            }

            if (i == count) {
                strcpy(words[count].word, word);
                words[count].count = 1;
                count++;
            } else {
                words[i].count++;
            }

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}