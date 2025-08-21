//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 256

char *dictionary[MAX_WORDS];
int dictionary_size = 0;

int load_dictionary(const char *filename)
{
    FILE *fp;
    char buffer[MAX_WORD_LEN];

    if ((fp = fopen(filename, "r")) == NULL) {
        perror("fopen");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Remove trailing newline.
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strlen(buffer) > 0) {
            // Convert the word to lowercase.
            for (int i = 0; i < strlen(buffer); i++) {
                buffer[i] = tolower(buffer[i]);
            }

            // Add the word to the dictionary.
            dictionary[dictionary_size++] = strdup(buffer);
        }
    }

    fclose(fp);

    return 0;
}

int check_spelling(const char *word)
{
    // Convert the word to lowercase.
    char lower_word[MAX_WORD_LEN];
    for (int i = 0; i < strlen(word); i++) {
        lower_word[i] = tolower(word[i]);
    }
    lower_word[strlen(word)] = '\0';

    // Perform a binary search of the dictionary.
    int low = 0;
    int high = dictionary_size - 1;
    int mid;

    while (low <= high) {
        mid = (low + high) / 2;

        int cmp = strcmp(lower_word, dictionary[mid]);

        if (cmp == 0) {
            return 1;
        } else if (cmp < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary> <text>\n", argv[0]);
        return -1;
    }

    // Load the dictionary.
    if (load_dictionary(argv[1]) != 0) {
        fprintf(stderr, "Error loading dictionary.\n");
        return -1;
    }

    // Open the text file.
    FILE *fp;
    char buffer[1024];

    if ((fp = fopen(argv[2], "r")) == NULL) {
        perror("fopen");
        return -1;
    }

    // Read the text file line by line.
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Tokenize the line into words.
        char *token = strtok(buffer, " ,;:.?!");

        while (token != NULL) {
            // Check the spelling of each word.
            if (!check_spelling(token)) {
                printf("Misspelled word: %s\n", token);
            }

            token = strtok(NULL, " ,;:.?!");
        }
    }

    fclose(fp);

    return 0;
}