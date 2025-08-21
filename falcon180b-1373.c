//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct alien_word {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
};

int read_words_from_file(FILE *file, struct alien_word words[]) {
    int count = 0;
    char line[MAX_WORD_LENGTH];

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        if (count >= MAX_WORDS) {
            printf("Error: Too many words in the file.\n");
            exit(1);
        }

        int i = 0;
        while (isspace(line[i])) {
            i++;
        }

        int j = 0;
        while (line[i]!= '\0' && j < MAX_WORD_LENGTH - 1) {
            words[count].english[j] = tolower(line[i]);
            i++;
            j++;
        }
        words[count].english[j] = '\0';

        i = 0;
        while (isspace(line[i])) {
            i++;
        }

        j = 0;
        while (line[i]!= '\0' && j < MAX_WORD_LENGTH - 1) {
            words[count].alien[j] = tolower(line[i]);
            i++;
            j++;
        }
        words[count].alien[j] = '\0';

        count++;
    }

    return count;
}

void write_words_to_file(FILE *file, struct alien_word words[], int count) {
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %s\n", words[i].english, words[i].alien);
    }
}

int main() {
    FILE *input_file, *output_file;
    struct alien_word words[MAX_WORDS];
    int count;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    count = read_words_from_file(input_file, words);

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    write_words_to_file(output_file, words, count);

    fclose(input_file);
    fclose(output_file);

    return 0;
}