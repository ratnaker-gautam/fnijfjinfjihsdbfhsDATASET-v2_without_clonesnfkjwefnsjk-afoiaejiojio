//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: complex
// Complex Text Processing Example Program

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to store a word and its frequency
typedef struct {
    char word[50];
    int frequency;
} word_t;

// Function to sort words based on frequency
int compare_words(const void *a, const void *b) {
    word_t *w1 = (word_t *)a;
    word_t *w2 = (word_t *)b;
    return w1->frequency - w2->frequency;
}

// Function to read a file and extract words
void read_file(const char *file_name, word_t *words, int *num_words) {
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Ignore words that are not alphabetic
            if (isalpha(token[0])) {
                // Check if the word is already in the list
                int i;
                for (i = 0; i < *num_words; i++) {
                    if (strcmp(token, words[i].word) == 0) {
                        // Increment the frequency if the word is already in the list
                        words[i].frequency++;
                        break;
                    }
                }
                if (i == *num_words) {
                    // Add the word to the list if it is not already in the list
                    strcpy(words[*num_words].word, token);
                    words[*num_words].frequency = 1;
                    (*num_words)++;
                }
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(fp);
}

// Function to print the top 10 most frequent words
void print_top_10(word_t *words, int num_words) {
    qsort(words, num_words, sizeof(word_t), compare_words);
    int i;
    for (i = 0; i < 10; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        exit(1);
    }

    word_t words[1000];
    int num_words = 0;
    read_file(argv[1], words, &num_words);
    print_top_10(words, num_words);

    return 0;
}