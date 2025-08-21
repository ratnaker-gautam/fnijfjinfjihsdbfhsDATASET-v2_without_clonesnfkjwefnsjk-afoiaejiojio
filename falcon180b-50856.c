//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[100];
    char *word;
    WordCount words[MAX_WORDS];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, 100, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            num_words++;
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file\n");
                return 1;
            }
            strcpy(words[num_words - 1].word, word);
            words[num_words - 1].count = 1;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Enter a word to spell check: ");
    scanf("%s", word);

    int found = 0;
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, words[i].word) == 0) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("%s is spelled correctly\n", word);
    } else {
        printf("%s is spelled incorrectly\n", word);
    }

    return 0;
}