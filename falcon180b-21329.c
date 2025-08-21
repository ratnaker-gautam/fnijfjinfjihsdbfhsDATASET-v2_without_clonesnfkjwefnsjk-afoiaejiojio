//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *input_file, *output_file;
    char line[MAX_WORD_LENGTH];
    int num_words = 0;
    struct word words[MAX_WORDS];
    char *filename = "input.txt";

    // Open input file
    input_file = fopen(filename, "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Read in words and store in array
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        words[num_words].word[0] = '\0';
        strcat(words[num_words].word, line);
        words[num_words].count = 1;
        num_words++;
    }

    // Close input file
    fclose(input_file);

    // Sort words by frequency
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                struct word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Open output file
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    // Write sorted words to output file
    for (int i = 0; i < num_words; i++) {
        fprintf(output_file, "%s %d\n", words[i].word, words[i].count);
    }

    // Close output file
    fclose(output_file);

    return 0;
}