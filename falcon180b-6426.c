//Falcon-180B DATASET v1.0 Category: Text processing ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    FILE *input_file;
    char line[MAX_LINE_SIZE];
    char *word;
    WordCount word_counts[26];
    int num_words = 0;
    int i;

    // Initialize all word counts to 0
    for (i = 0; i < 26; i++) {
        word_counts[i].count = 0;
    }

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file line by line
    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        num_words = 0;
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Convert word to lowercase
            for (i = 0; i < strlen(word); i++) {
                if (word[i] >= 'A' && word[i] <= 'Z') {
                    word[i] = word[i] + 'a' - 'A';
                }
            }

            // Increment word count for first letter of word
            if (word[0] >= 'a' && word[0] <= 'z') {
                word_counts[word[0] - 'a'].count++;
            }

            num_words++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Close input file
    fclose(input_file);

    // Print word counts
    printf("Word counts:\n");
    for (i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %d\n", i + 'a', word_counts[i].count);
        }
    }

    // Print total number of words
    printf("\nTotal number of words: %d\n", num_words);

    return 0;
}