//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char ch;
    struct word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read words from file
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            strcpy(words[num_words].word, "");
            int i = 0;
            while (isalpha(ch)) {
                words[num_words].word[i++] = tolower(ch);
                ch = fgetc(file);
            }
            words[num_words].word[i] = '\0';
            words[num_words].count = 1;
            num_words++;
        }
    }

    // Sort words alphabetically
    for (int i = 0; i < num_words - 1; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                struct word temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print sorted words and their frequencies
    printf("Sorted words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}