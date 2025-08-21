//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Donald Knuth
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare_words(const void* a, const void* b) {
    const Word* wordA = (const Word*) a;
    const Word* wordB = (const Word*) b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    Word words[MAX_NUM_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                printf("Error: Word is too long - \"%s\".\n", token);
                return 1;
            }

            for (int i = 0; i < len; i++) {
                if (!isalpha(token[i])) {
                    printf("Error: Word contains non-alphabetic character - \"%s\".\n", token);
                    return 1;
                }
            }

            Word* word = &words[num_words];
            strcpy(word->word, token);
            word->count = 1;
            num_words++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, num_words, sizeof(Word), compare_words);

    for (int i = 0; i < num_words; i++) {
        Word* word = &words[i];
        printf("%s: %d\n", word->word, word->count);
    }

    fclose(file);
    return 0;
}