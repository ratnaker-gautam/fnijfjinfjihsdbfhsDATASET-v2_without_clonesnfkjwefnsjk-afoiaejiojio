//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 256
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_character(char c) {
    return isalnum(c) || c == '\'';
}

void process_text(FILE *file, WordCount *word_counts, int *word_count) {
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        
        while (token != NULL) {
            char cleaned_word[MAX_WORD_LENGTH] = {0};
            int j = 0;
            for (int i = 0; token[i]; i++) {
                if (is_valid_character(token[i])) {
                    cleaned_word[j++] = token[i];
                }
            }
            cleaned_word[j] = '\0';
            if (strlen(cleaned_word) > 0) {
                to_lowercase(cleaned_word);
                
                int found = 0;
                for (int i = 0; i < *word_count; i++) {
                    if (strcmp(word_counts[i].word, cleaned_word) == 0) {
                        word_counts[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found && *word_count < MAX_WORDS) {
                    word_counts[*word_count].word = strdup(cleaned_word);
                    word_counts[*word_count].count = 1;
                    (*word_count)++;
                }
            }
            token = strtok(NULL, " \n");
        }
    }
}

void sort_words(WordCount *word_counts, int word_count) {
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (word_counts[i].count < word_counts[j].count) {
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }
}

void print_word_counts(WordCount *word_counts, int word_count) {
    printf("Word Counts:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void free_word_counts(WordCount *word_counts, int word_count) {
    for (int i = 0; i < word_count; i++) {
        free(word_counts[i].word);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Unable to open file");
        return EXIT_FAILURE;
    }

    WordCount word_counts[MAX_WORDS] = {0};
    int word_count = 0;

    process_text(file, word_counts, &word_count);
    fclose(file);

    sort_words(word_counts, word_count);
    print_word_counts(word_counts, word_count);
    
    free_word_counts(word_counts, word_count);
    return EXIT_SUCCESS;
}