//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_WORD_LENGTH 20
#define MAX_LINE_LENGTH 100

// Structure to hold the word count data
typedef struct {
    int word_count[20]; // Array to store word counts
    int total_words;   // Total number of words in the text
} word_count_t;

// Function to count the number of words in a given line
void count_words(char *line, word_count_t *word_count) {
    int i, j;
    for (i = 0; line[i] != '\0'; i++) {
        if (isalpha(line[i])) {
            // Check if the current character is a word character
            for (j = i + 1; j < strlen(line); j++) {
                if (!isalnum(line[j])) {
                    // If we find a non-alphanumeric character, mark the current word as ended
                    word_count->word_count[i - 'a']++;
                    break;
                }
            }
        }
    }
    word_count->total_words++;
}

// Function to recursively count the number of words in a given text
void count_words_recursive(char *text, word_count_t *word_count) {
    int len = strlen(text);
    if (len == 0) {
        return;
    }
    // Split the text into lines
    char *lines[len / MAX_LINE_LENGTH + 1];
    int line_len = 0;
    for (int i = 0; i < len; i++) {
        if (text[i] == '\n') {
            lines[line_len] = text + line_len;
            line_len = i - line_len;
            word_count_t word_count_line;
            count_words(lines[line_len], &word_count_line);
            for (int j = 0; j < 20; j++) {
                word_count->word_count[j] += word_count_line.word_count[j];
            }
            line_len = 0;
        }
    }
    if (line_len > 0) {
        lines[line_len] = text + line_len;
        word_count_t word_count_line;
        count_words(lines[line_len], &word_count_line);
        for (int j = 0; j < 20; j++) {
            word_count->word_count[j] += word_count_line.word_count[j];
        }
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog";
    word_count_t word_count;
    count_words_recursive(text, &word_count);
    for (int i = 0; i < 20; i++) {
        printf("%d\t%s\n", word_count.word_count[i], i == 0 ? "The" : "");
    }
    return 0;
}