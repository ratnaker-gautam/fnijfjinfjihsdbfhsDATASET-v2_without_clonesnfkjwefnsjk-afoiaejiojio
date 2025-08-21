//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LENGTH 1024

int main() {
    char *text = "The quick brown fox jumps over the lazy dog";
    char *filtered_text = "The quick brown fox jumps over the lazy dog";
    char *replaced_text = "The quick brown fox jumps over the lazy cat";

    // Replace all occurrences of "dog" with "cat"
    replace_words(text, "dog", "cat");

    // Calculate the frequency of each word in the text
    frequency_analysis(text);

    // Print the frequency of each word in the text
    print_frequencies(text);

    // Remove all words that appear less than 3 times in the text
    clean_text(text);

    // Print the filtered text
    printf("%s\n", filtered_text);

    return 0;
}

// Replace all occurrences of "old" words with "new" words
void replace_words(char *text, char *old_word, char *new_word) {
    int i, j;
    for (i = 0; text[i] != '\0'; i++) {
        if (strchr(text + i, old_word[0])) {
            for (j = 0; j < strlen(old_word); j++) {
                text[i + j] = new_word[j];
            }
        }
    }
}

// Calculate the frequency of each word in the text
void frequency_analysis(char *text) {
    int i, j, freq[26];
    for (i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            freq[text[i] - 'a']++;
        }
    }
    for (i = 0; i < 26; i++) {
        if (freq[i]) {
            printf("%c: %d\n", i + 'a', freq[i]);
        }
    }
}

// Print the frequency of each word in the text
void print_frequencies(char *text) {
    int i, j, freq[26];
    for (i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            freq[text[i] - 'a']++;
        }
    }
    for (i = 0; i < 26; i++) {
        if (freq[i]) {
            printf("%c: %d\n", i + 'a', freq[i]);
        }
    }
}

// Remove all words that appear less than 3 times in the text
void clean_text(char *text) {
    int i, j, freq[26];
    for (i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            freq[text[i] - 'a']++;
        }
    }
    for (i = 0; i < 26; i++) {
        if (freq[i] < 3) {
            for (j = 0; text[i + j] != '\0'; j++) {
                text[i + j] = ' ';
            }
        }
    }
}