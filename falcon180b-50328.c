//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
};

int main() {
    FILE *input_file, *output_file;
    char line[100];
    int num_words = 0;
    struct word words[MAX_WORDS];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        int i = 0;
        char *token = strtok(line, " ");
        while (token!= NULL && i < MAX_WORDS) {
            strcpy(words[i].english, token);
            strcpy(words[i].alien, "");
            i++;
            token = strtok(NULL, " ");
        }
        num_words = i;
    }

    fclose(input_file);

    for (int i = 0; i < num_words; i++) {
        char *english_word = words[i].english;
        char *alien_word = words[i].alien;

        for (int j = 0; j < strlen(english_word); j++) {
            if (isalpha(english_word[j])) {
                char letter = tolower(english_word[j]);
                if (letter == 'a' || letter == 'e' || letter == 'i' || letter == 'o' || letter == 'u') {
                    alien_word[j] = 'o';
                } else {
                    alien_word[j] = letter + 1;
                }
            }
        }

        fprintf(output_file, "%s %s\n", words[i].english, words[i].alien);
    }

    fclose(output_file);

    return 0;
}