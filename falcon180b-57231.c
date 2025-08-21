//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define WORD_LENGTH_MIN 3
#define WORD_LENGTH_MAX 10

typedef struct {
    char word[WORD_LENGTH_MAX];
    int length;
} Word;

void generate_random_word(Word* word) {
    const char* consonants = "bcdfghjklmnpqrstvwxyz";
    const char* vowels = "aeiou";
    const char* word_template = "c%s%s%s%s%s%s%s%s%s%s";
    char random_word[WORD_LENGTH_MAX] = {0};

    srand(time(NULL));
    int random_index;

    // First character must be a consonant
    random_word[0] = consonants[rand() % strlen(consonants)];

    // Remaining characters can be either consonants or vowels
    for (int i = 1; i < word->length; i++) {
        random_index = rand() % 2;
        if (random_index == 0) {
            random_word[i] = consonants[rand() % strlen(consonants)];
        } else {
            random_word[i] = vowels[rand() % strlen(vowels)];
        }
    }

    sprintf(word->word, word_template, random_word);
    word->length = strlen(word->word);
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    Word words[MAX_WORDS];
    int num_words = 0;

    char line[1000];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: too many words in input file.\n");
            fclose(input_file);
            return 1;
        }

        Word* word = &words[num_words];
        generate_random_word(word);
        num_words++;
    }

    fclose(input_file);

    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    for (int i = 0; i < num_words; i++) {
        fprintf(output_file, "%s\n", words[i].word);
    }

    fclose(output_file);

    return 0;
}