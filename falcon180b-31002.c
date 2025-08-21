//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_FILE_SIZE 1000000
#define MAX_WORDS 10000

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct WordCount *word_count_array;
int num_words;

void read_file(char *filename) {
    FILE *file;
    char line[MAX_FILE_SIZE];
    char *token;
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    word_count_array = malloc(MAX_WORDS * sizeof(struct WordCount));
    num_words = 0;

    while (fgets(line, MAX_FILE_SIZE, file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v.,!?;:\"'()[]{}<>");
        while (token!= NULL) {
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            if (strlen(token) > 0) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many unique words in file\n");
                    exit(1);
                }
                strcpy(word_count_array[num_words].word, token);
                word_count_array[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v.,!?;:\"'()[]{}<>");
        }
    }

    fclose(file);
}

void print_word_counts(void) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_count_array[i].word, word_count_array[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    read_file(argv[1]);
    print_word_counts();

    return 0;
}