//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
};

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    int num_words = 0;
    struct word words[MAX_WORDS];
    char line[MAX_WORD_LENGTH];

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0' && line[i]!= '\n') {
            if (isalpha(line[i])) {
                words[num_words].english[i] = toupper(line[i]);
            }
            i++;
        }
        words[num_words].english[i] = '\0';
        num_words++;
    }

    for (int i = 0; i < num_words; i++) {
        int j = 0;
        while (words[i].english[j]!= '\0') {
            if (isalpha(words[i].english[j])) {
                words[i].alien[j] = 'a' + (int)words[i].english[j] - 65;
            } else {
                words[i].alien[j] = words[i].english[j];
            }
            j++;
        }
        words[i].alien[j] = '\0';
    }

    for (int i = 0; i < num_words; i++) {
        fprintf(output_file, "%s -> %s\n", words[i].english, words[i].alien);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}