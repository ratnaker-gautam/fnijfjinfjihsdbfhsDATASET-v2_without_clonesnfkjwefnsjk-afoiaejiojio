//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *word;
    WordCount word_counts[MAX_LINE_LENGTH];
    int num_words = 0;
    int i;

    // Open the input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Split the line into words
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Check if the word is already in the word_counts array
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    // If it is, increment the count
                    word_counts[i].count++;
                    break;
                }
            }
            // If it's not in the array, add it
            if (i == num_words) {
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            // Move on to the next word
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Close the input file
    fclose(file);

    // Sort the word_counts array by count
    for (i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (word_counts[j].count > word_counts[i].count) {
                // Swap the elements
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }

    // Print the word counts
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}