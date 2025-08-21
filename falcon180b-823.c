//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char english[MAX_WORD_LEN];
    char cat[MAX_WORD_LEN];
} word_t;

int main() {
    word_t words[MAX_WORDS];
    int num_words = 0;

    // Load words from file
    FILE* fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open words.txt\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                return 1;
            }

            strncpy(words[num_words].english, word, MAX_WORD_LEN);
            strncpy(words[num_words].cat, "", MAX_WORD_LEN);

            num_words++;
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    // Translate text
    char input_text[1024];
    printf("Enter text to translate: ");
    fgets(input_text, sizeof(input_text), stdin);

    char output_text[1024] = "";
    int output_pos = 0;

    char* word = strtok(input_text, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i].english) == 0) {
                strncat(output_text, words[i].cat, MAX_WORD_LEN - output_pos);
                output_pos += strlen(words[i].cat);
                break;
            }
        }

        if (i == num_words) {
            strncat(output_text, word, MAX_WORD_LEN - output_pos);
            output_pos += strlen(word);
        }

        word = strtok(NULL, " ");
    }

    printf("Translated text: %s\n", output_text);

    return 0;
}