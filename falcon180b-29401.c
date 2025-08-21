//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE* file, WordCount words[MAX_WORDS]) {
    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
                for (int j = 0; j < word_length; j++) {
                    if (!isalpha(word[j])) {
                        word[j] = '\0';
                    }
                }
                for (int k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        break;
                    } else if (strcmp(words[k].word, "") == 0) {
                        strcpy(words[k].word, word);
                        words[k].count = 1;
                        break;
                    }
                }
            }
            word = strtok(NULL, ",.?!;:");
            i++;
        }
    }
}

void print_word_counts(WordCount words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount words[MAX_WORDS];
    read_file(file, words);
    fclose(file);

    print_word_counts(words);

    return 0;
}