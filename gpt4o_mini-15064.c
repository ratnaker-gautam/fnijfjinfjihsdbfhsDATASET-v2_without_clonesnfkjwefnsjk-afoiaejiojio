//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_DICT_SIZE 10000

// Function declarations
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LEN]);
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LEN], int dict_size);
int levenshtein_distance(const char *a, const char *b);
void suggest_corrections(const char *word, char dictionary[][MAX_WORD_LEN], int dict_size);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    char dictionary[MAX_DICT_SIZE][MAX_WORD_LEN];
    int dict_size = load_dictionary(argv[1], dictionary);
    if (dict_size < 0) {
        printf("Failed to load dictionary.\n");
        return 1;
    }

    FILE *text_file = fopen(argv[2], "r");
    if (!text_file) {
        printf("Failed to open text file.\n");
        return 1;
    }

    char word[MAX_WORD_LEN];
    while (fscanf(text_file, "%s", word) != EOF) {
        // Remove punctuation and convert to lowercase
        for (int i = 0; word[i]; i++) {
            word[i] = tolower(word[i]);
            if (ispunct(word[i])) {
                word[i] = '\0';
                break;
            }
        }
        if (!is_word_in_dictionary(word, dictionary, dict_size)) {
            printf("Misspelled word: %s\n", word);
            suggest_corrections(word, dictionary, dict_size);
        }
    }

    fclose(text_file);
    return 0;
}

// Function to load the dictionary from a file
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LEN]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }
    
    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LEN, file) && count < MAX_DICT_SIZE) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0';
        count++;
    }
    
    fclose(file);
    return count;
}

// Check if a word is in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LEN], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Calculate the Levenshtein distance between two strings
int levenshtein_distance(const char *a, const char *b) {
    int len_a = strlen(a);
    int len_b = strlen(b);
    int dp[len_a + 1][len_b + 1];

    for (int i = 0; i <= len_a; i++) dp[i][0] = i;
    for (int j = 0; j <= len_b; j++) dp[0][j] = j;

    for (int i = 1; i <= len_a; i++) {
        for (int j = 1; j <= len_b; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            dp[i][j] = fmin(fmin(dp[i - 1][j] + 1, dp[i][j - 1] + 1), dp[i - 1][j - 1] + cost);
        }
    }
    return dp[len_a][len_b];
}

// Suggest corrections for a misspelled word based on Levenshtein distance
void suggest_corrections(const char *word, char dictionary[][MAX_WORD_LEN], int dict_size) {
    printf("Suggestions: ");
    int found_suggestion = 0;
    for (int i = 0; i < dict_size; i++) {
        if (levenshtein_distance(word, dictionary[i]) <= 2) { // Allow a distance of 2 for suggestions
            printf("%s ", dictionary[i]);
            found_suggestion = 1;
        }
    }
    if (!found_suggestion) {
        printf("No suggestions available.");
    }
    printf("\n");
}