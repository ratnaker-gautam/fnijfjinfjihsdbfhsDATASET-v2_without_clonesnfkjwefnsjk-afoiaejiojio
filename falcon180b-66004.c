//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void read_file(char* filename, WordFrequency words[MAX_WORDS]) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char line[1000];
    while (fgets(line, sizeof(line), file)) {
        int word_count = 0;
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int length = strlen(word);
            if (length > MAX_WORD_LENGTH) {
                length = MAX_WORD_LENGTH;
            }
            strncpy(words[word_count].word, word, length);
            words[word_count].word[length] = '\0';
            words[word_count].count++;
            word_count++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void print_frequencies(WordFrequency words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    WordFrequency words[MAX_WORDS];
    read_file(argv[1], words);
    print_frequencies(words);

    return 0;
}