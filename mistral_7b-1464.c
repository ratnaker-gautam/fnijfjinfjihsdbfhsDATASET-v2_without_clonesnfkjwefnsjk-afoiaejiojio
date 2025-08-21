//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: funny
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_WORDS 100000
#define WORD_SIZE 50
#define BUFFER_SIZE 1024
#define MIN_FREQUENCY 5

// Struct for storing word and frequency
typedef struct Word {
    char word[WORD_SIZE];
    int freq;
} Word;

// Function to check if a character is alphabet or not
bool is_alphabet(char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
        return true;
    }
    return false;
}

// Function to read a word from a file
void read_word(char *filename, Word words[]){
    int fd = open(filename, O_RDONLY);
    char buffer[BUFFER_SIZE];
    int index = 0;
    char *token = NULL;

    if (fd < 0) {
        printf("Unable to open file %s\n", filename);
        exit(1);
    }

    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        token = strtok(buffer, " ,.!?:;\"'()[]{}<>\n\t\r");
        while (token != NULL) {
            int i = 0;
            bool word_found = false;

            // Check if word already exists in the array
            for (; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].freq++;
                    word_found = true;
                    break;
                }
            }

            // If word is not present in the array, add it
            if (!word_found) {
                strcpy(words[i].word, token);
                words[i].freq = 1;
                i = MAX_WORDS;
            }

            token = strtok(NULL, " ,.!?:;\"'()[]{}<>\n\t\r");
        }
    }

    close(fd);
}

// Function to print words with frequency greater than MIN_FREQUENCY
void print_frequent_words(Word words[]) {
    int i;

    printf("\nFrequent Words:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].freq > MIN_FREQUENCY) {
            printf("%s : %d\n", words[i].word, words[i].freq);
        }
    }
}

int main(int argc, char *argv[]) {
    Word words[MAX_WORDS];

    if (argc != 2) {
        printf("Usage : %s <filename>\n", argv[0]);
        exit(1);
    }

    clock_t start = clock();
    read_word(argv[1], words);
    print_frequent_words(words);
    clock_t end = clock();

    printf("\nElasped time : %f seconds\n", (float)(end - start) / CLOCKS_PER_SEC);

    return 0;
}