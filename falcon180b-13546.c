//Falcon-180B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

struct word_count {
    char word[WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char filename[100] = "input.txt";
    char line[100];
    char *token;
    int num_words = 0;
    struct word_count words[MAX_WORDS] = {{"", 0}};

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, 100, file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words < MAX_WORDS) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            } else {
                printf("Reached maximum number of words.\n");
                break;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}