//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE* file, WordCount words[], int* num_words) {
    char line[1000];
    char* token;
    int i = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:\"'()[]{}<>");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
            token = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }
    *num_words = i;
}

void sort_words(WordCount words[], int num_words) {
    int i, j;
    char temp[MAX_WORD_LENGTH];
    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                strcpy(temp, words[i].word);
                strcpy(words[i].word, words[j].word);
                strcpy(words[j].word, temp);
                words[i].count ^= words[j].count;
                words[j].count ^= words[i].count;
                words[i].count ^= words[j].count;
            }
        }
    }
}

void print_words(WordCount words[], int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char** argv) {
    FILE* file;
    WordCount words[MAX_WORDS];
    int num_words = 0;
    char* filename;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    filename = argv[1];
    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_file(file, words, &num_words);
    sort_words(words, num_words);
    print_words(words, num_words);

    fclose(file);
    return 0;
}