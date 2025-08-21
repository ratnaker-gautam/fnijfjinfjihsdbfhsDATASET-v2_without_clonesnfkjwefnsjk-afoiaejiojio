//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define DICTIONARY_SIZE 1000

// Function to calculate the minimal edit distance
int edit_distance(const char *s1, const char *s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    int dp[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++) dp[i][0] = i;
    for (int j = 0; j <= len2; j++) dp[0][j] = j;

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1]; // No cost
            } else {
                dp[i][j] = 1 + (dp[i - 1][j - 1] < dp[i - 1][j] ? 
                                (dp[i - 1][j - 1] < dp[i][j - 1] ? 
                                dp[i - 1][j - 1] : dp[i][j - 1]) 
                                : (dp[i - 1][j] < dp[i][j - 1] ? 
                                   dp[i - 1][j] : dp[i][j - 1]));
            }
        }
    }
    return dp[len1][len2];
}

// Function to read dictionary from a file
int load_dictionary(const char *filename, char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Dictionary file not found!\n");
        return 0;
    }
    
    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LEN, file) && count < DICTIONARY_SIZE) {
        dictionary[count][strcspn(dictionary[count], "\n")] = '\0'; // Remove newline character
        count++;
    }
    fclose(file);
    return count;
}

// Function to check spelling
void check_spelling(const char *text, char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN], int dict_size) {
    char word[MAX_WORD_LEN];
    int found, min_distance, best_match_idx;

    const char *delimiter = " ,.!?;:\n";
    char *token = strtok((char *)text, delimiter);
    
    while (token != NULL) {
        found = 0;
        for (int i = 0; i < dict_size; i++) {
            if (strcasecmp(token, dictionary[i]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("Misspelled word: %s\n", token);
            min_distance = MAX_WORD_LEN;
            best_match_idx = -1;

            for (int i = 0; i < dict_size; i++) {
                int distance = edit_distance(token, dictionary[i]);
                if (distance < min_distance) {
                    min_distance = distance;
                    best_match_idx = i;
                }
            }
            if (best_match_idx != -1) {
                printf("Did you mean: %s?\n", dictionary[best_match_idx]);
            }
        }
        token = strtok(NULL, delimiter);
    }
}

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN];
    int dict_size = load_dictionary("dictionary.txt", dictionary);
    
    if (dict_size == 0) return 1;

    char text[1024];
    printf("Enter your text (end with CTRL+D):\n");
    fgets(text, sizeof(text), stdin);

    check_spelling(text, dictionary, dict_size);

    return 0;
}