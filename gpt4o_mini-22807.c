//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 500

void to_upper(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_stop_word(const char *word) {
    const char *stop_words[] = {"A", "AN", "THE", "AND", "OR", "BUT", "IF", "IS", "ARE", "TO", "IN", "FOR", "WITH", NULL};
    for (int i = 0; stop_words[i] != NULL; i++) {
        if (strcmp(word, stop_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void process_text(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n");
        while (token) {
            if (!is_stop_word(token)) {
                strncpy(words[word_count], token, MAX_WORD_LENGTH - 1);
                words[word_count][MAX_WORD_LENGTH - 1] = '\0';
                word_count++;
            }
            token = strtok(NULL, " \t\n");
        }
    }
    fclose(file);

    printf("\n--- Processed Words ---\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s\n", words[i]);
    }

    int longest_length = 0, shortest_length = MAX_WORD_LENGTH, total_length = 0;
    char longest_word[MAX_WORD_LENGTH], shortest_word[MAX_WORD_LENGTH];
    
    for (int i = 0; i < word_count; i++) {
        int length = strlen(words[i]);
        total_length += length;

        if (length > longest_length) {
            longest_length = length;
            strncpy(longest_word, words[i], MAX_WORD_LENGTH - 1);
            longest_word[MAX_WORD_LENGTH - 1] = '\0';
        }

        if (length < shortest_length && length > 0) {
            shortest_length = length;
            strncpy(shortest_word, words[i], MAX_WORD_LENGTH - 1);
            shortest_word[MAX_WORD_LENGTH - 1] = '\0';
        }
    }

    if (word_count > 0) {
        double average_length = (double)total_length / word_count;
        printf("\n--- Word Statistics ---\n");
        printf("Total Words: %d\n", word_count);
        printf("Longest Word: %s (Length: %d)\n", longest_word, longest_length);
        printf("Shortest Word: %s (Length: %d)\n", shortest_word, shortest_length);
        printf("Average Length: %.2f\n", average_length);
    }

    printf("\n--- Words in Uppercase ---\n");
    for (int i = 0; i < word_count; i++) {
        char word_upper[MAX_WORD_LENGTH];
        strncpy(word_upper, words[i], MAX_WORD_LENGTH - 1);
        word_upper[MAX_WORD_LENGTH - 1] = '\0';
        to_upper(word_upper);
        printf("%s\n", word_upper);
    }

    printf("\n--- Words in Lowercase ---\n");
    for (int i = 0; i < word_count; i++) {
        char word_lower[MAX_WORD_LENGTH];
        strncpy(word_lower, words[i], MAX_WORD_LENGTH - 1);
        word_lower[MAX_WORD_LENGTH - 1] = '\0';
        to_lower(word_lower);
        printf("%s\n", word_lower);
    }

}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_text(argv[1]);

    return EXIT_SUCCESS;
}