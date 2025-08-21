//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME 100
#define MAX_WORD_LENGTH 50

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_word_char(char c) {
    return isalpha(c) || c == '\''; // Allow apostrophes for words like "don't"
}

void process_word(struct WordCount *wc, const char *word) {
    if (strlen(word) > 0) {
        for (int i = 0; i < wc->count; i++) {
            if (strcmp(wc[i].word, word) == 0) {
                wc[i].count++;
                return;
            }
        }
        // If word isn't found, add it to the list
        strcpy(wc[wc->count].word, word);
        wc[wc->count].count = 1;
        wc->count++;
    }
}

void word_count_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    struct WordCount wc[1000] = { {"", 0} };
    char word[MAX_WORD_LENGTH];
    char c;
    int index = 0;

    while ((c = fgetc(file)) != EOF) {
        if (is_word_char(c)) {
            word[index++] = c; // build word character by character
        } else if (index > 0) {
            word[index] = '\0'; // Terminate the word
            to_lowercase(word);
            process_word(wc, word);
            index = 0; // Reset index for next word
        }
    }
    if (index > 0) { // Handle last word if needed
        word[index] = '\0';
        to_lowercase(word);
        process_word(wc, word);
    }

    fclose(file);

    printf("\nWord Count:\n");
    for (int i = 0; i < 1000 && wc[i].count > 0; i++) {
        printf("%s: %d\n", wc[i].word, wc[i].count);
    }
}

void print_help() {
    printf("Usage: wordcount <filename>\n");
    printf("Counts the occurrences of each word in the specified file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_help();
        return EXIT_FAILURE;
    }

    word_count_from_file(argv[1]);
    return EXIT_SUCCESS;
}