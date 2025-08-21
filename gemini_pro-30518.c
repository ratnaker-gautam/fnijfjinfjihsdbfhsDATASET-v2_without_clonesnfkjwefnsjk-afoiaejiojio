//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN+1];
    int count;
} word_t;

int compare_words(const void *a, const void *b) {
    return strcmp(((word_t *)a)->word, ((word_t *)b)->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <dictionary> [<text>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Load the dictionary into an array of words.
    FILE *dict_file = fopen(argv[1], "r");
    if (dict_file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    word_t words[MAX_WORDS];
    int num_words = 0;

    char line[MAX_WORD_LEN+1];
    while (fgets(line, MAX_WORD_LEN+1, dict_file) != NULL) {
        // Remove the newline character from the end of the line.
        line[strcspn(line, "\n")] = '\0';
        
        // Add the word to the array of words.
        strcpy(words[num_words].word, line);
        words[num_words].count = 0;
        num_words++;
    }

    fclose(dict_file);

    // Sort the array of words.
    qsort(words, num_words, sizeof(word_t), compare_words);

    // Check the spelling of the words in the text file.
    FILE *text_file;
    if (argc >= 3) {
        text_file = fopen(argv[2], "r");
        if (text_file == NULL) {
            perror("fopen");
            return EXIT_FAILURE;
        }
    } else {
        text_file = stdin;
    }

    char word[MAX_WORD_LEN+1];
    while (fscanf(text_file, "%s", word) != EOF) {
        // Convert the word to lowercase.
        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        // Check if the word is in the dictionary.
        int found = 0;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].word) == 0) {
                found = 1;
                break;
            }
        }

        // Print the word if it is not in the dictionary.
        if (!found) {
            printf("%s\n", word);
        }
    }

    fclose(text_file);

    return EXIT_SUCCESS;
}