//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char *input_filename = argv[1];
    char line[MAX_WORD_LENGTH];
    word_t words[MAX_WORDS];
    int num_words = 0;
    int i;
    int word_length;
    char *word;
    char *delimiter = " \t\n\r\f\v.,?!;:\"'`-"; // delimiters for word tokenization
    int delimiter_length = strlen(delimiter);

    // open input file
    input_file = fopen(input_filename, "r");

    if (input_file == NULL) {
        printf("Error: could not open file %s\n", input_filename);
        exit(1);
    }

    // read input file line by line
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        word_length = strlen(line);

        // tokenize line into words
        word = strtok(line, delimiter);
        while (word!= NULL) {
            // ignore empty words
            if (strlen(word) == 0) {
                word = strtok(NULL, delimiter);
                continue;
            }

            // convert word to lowercase
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // check if word already exists in words array
            i = 0;
            while (i < num_words && strcmp(words[i].word, word)!= 0) {
                i++;
            }

            // if word does not exist, add it to words array
            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            } else { // if word already exists, increment its count
                words[i].count++;
            }

            word = strtok(NULL, delimiter);
        }
    }

    // close input file
    fclose(input_file);

    // sort words array by count in descending order
    for (i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (words[j].count > words[i].count) {
                strcpy(words[i].word, words[j].word);
                words[i].count = words[j].count;
                strcpy(words[j].word, words[i].word);
                words[j].count = words[i].count;
            }
        }
    }

    // print sorted words array
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}