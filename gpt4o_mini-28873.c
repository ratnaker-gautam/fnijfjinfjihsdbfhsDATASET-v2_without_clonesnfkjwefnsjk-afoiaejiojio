//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SUGGESTIONS 5
#define DICTIONARY_SIZE 10000

char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
int dict_size = 0;

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open dictionary file");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(dictionary[dict_size], MAX_WORD_LENGTH, file) != NULL) {
        dictionary[dict_size][strcspn(dictionary[dict_size], "\n")] = '\0'; // Remove newline
        dict_size++;
    }
    
    fclose(file);
}

int is_word_in_dictionary(const char *word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcasecmp(dictionary[i], word) == 0) { // Case insensitive comparison
            return 1;
        }
    }
    return 0;
}

int levenshtein_distance(const char *s1, const char *s2) {
    int len1 = strlen(s1);
    int len2 = strlen(s2);
    int d[len1 + 1][len2 + 1];

    for (int i = 0; i <= len1; i++) d[i][0] = i;
    for (int j = 0; j <= len2; j++) d[0][j] = j;

    for (int i = 1; i <= len1; i++) {
        for (int j = 1; j <= len2; j++) {
            int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
            d[i][j] = fmin(fmin(d[i - 1][j] + 1, d[i][j - 1] + 1), d[i - 1][j - 1] + cost);
        }
    }

    return d[len1][len2];
}

void suggest_words(const char *word) {
    char suggestions[MAX_SUGGESTIONS][MAX_WORD_LENGTH];
    int suggestion_count = 0;

    for (int i = 0; i < dict_size && suggestion_count < MAX_SUGGESTIONS; i++) {
        int distance = levenshtein_distance(word, dictionary[i]);
        if (distance == 1) { // Only suggest if the distance is 1
            strcpy(suggestions[suggestion_count++], dictionary[i]);
        }
    }

    if (suggestion_count > 0) {
        printf("Suggestions for '%s': ", word);
        for (int i = 0; i < suggestion_count; i++) {
            printf("%s", suggestions[i]);
            if (i < suggestion_count - 1) printf(", ");
        }
        printf("\n");
    } else {
        printf("No suggestions available for '%s'.\n", word);
    }
}

void spell_check(const char *text) {
    char word[MAX_WORD_LENGTH];
    int index = 0;

    for (int i = 0; i <= strlen(text); i++) {
        if (isalnum(text[i])) {
            word[index++] = text[i];
        } else {
            if (index > 0) {
                word[index] = '\0';
                if (!is_word_in_dictionary(word)) {
                    printf("'%s' is not in the dictionary. ", word);
                    suggest_words(word);
                }
                index = 0; // reset index for next word
            }
        }
    }
}

int main() {
    load_dictionary("dictionary.txt");

    char input_text[1000];
    printf("Enter text to spell check:\n");
    fgets(input_text, sizeof(input_text), stdin);
    spell_check(input_text);

    return 0;
}