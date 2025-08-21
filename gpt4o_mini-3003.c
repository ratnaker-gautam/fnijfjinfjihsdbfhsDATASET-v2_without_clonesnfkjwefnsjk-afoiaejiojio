//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[50];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_character(char c) {
    return isalpha(c) || c == '\''; // Allow letters and apostrophes
}

void process_text(const char *filename, WordCount *words, int *word_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            to_lowercase(token);
            // Check each character in the token
            for (int i = 0; token[i]; i++) {
                if (!is_valid_character(token[i])) {
                    token[i] = '\0'; // Remove invalid characters
                }
            }
            if (strlen(token) > 0) {
                int found = 0;
                for (int i = 0; i < *word_count; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        words[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found && *word_count < MAX_WORD_COUNT) {
                    strcpy(words[*word_count].word, token);
                    words[*word_count].count = 1;
                    (*word_count)++;
                }
            }
            token = strtok(NULL, " \n");
        }
    }
    
    fclose(file);
}

void print_word_counts(const WordCount *words, int word_count) {
    printf("\nWord Frequency Count:\n");
    printf("%-20s%10s\n", "Word", "Count");
    printf("---------------------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%-20s%10d\n", words[i].word, words[i].count);
    }
}

void sort_word_counts(WordCount *words, int word_count) {
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = 0; j < word_count - i - 1; j++) {
            if (words[j].count < words[j + 1].count) {
                WordCount temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    WordCount words[MAX_WORD_COUNT];
    int word_count = 0;

    process_text(argv[1], words, &word_count);
    
    sort_word_counts(words, word_count);
    print_word_counts(words, word_count);

    return 0;
}