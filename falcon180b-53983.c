//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    // Open file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    // Read file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Tokenize line into words
        token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            // Check if word already exists in array
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    // Word already exists, increment count
                    words[i].count++;
                    break;
                }
            }
            // Word does not exist, add to array
            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            // Get next word token
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    // Print word count
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close file
    fclose(file);

    return 0;
}