//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define WORD_LEN 50

struct word {
    char word[WORD_LEN];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    struct word words[MAX_WORDS];
    int num_words = 0;
    char line[1000];
    char *word;
    int i;

    // Open the file for reading
    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read the file line by line
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Check if the word is already in the array
            int j;
            for (j = 0; j < num_words; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            // Add the word to the array if it's not already there
            if (j == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Print the frequency of each word
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the file
    fclose(file);

    return 0;
}