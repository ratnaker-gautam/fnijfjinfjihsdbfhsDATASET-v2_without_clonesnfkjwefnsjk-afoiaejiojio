//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(FILE* file, Word words[], int num_words) {
    char line[MAX_LINE_LENGTH];
    char* word;
    char* token;
    int i;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        word = strtok(line, " \t\n\r\f\v.,?!;:\"'()[]{}<>");
        while (word!= NULL) {
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words == MAX_NUM_WORDS) {
                    printf("Error: Too many unique words.\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n\r\f\v.,?!;:\"'()[]{}<>");
        }
    }
}

void print_words(Word words[], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    FILE* file;
    Word words[MAX_NUM_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_file(file, words, num_words);
    fclose(file);

    print_words(words, num_words);

    return 0;
}