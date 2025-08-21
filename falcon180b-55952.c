//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCountPair;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCountPair word_count_table[26]; // assuming 26 letters in English alphabet

    memset(word_count_table, 0, sizeof(word_count_table));

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: File not found or cannot be opened.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int word_count = 0;
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (isalpha(token[i])) {
                    int letter_index = tolower(token[i]) - 'a';
                    word_count_table[letter_index].count++;
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (int i = 0; i < 26; i++) {
        if (word_count_table[i].count > 0) {
            printf("%c: %d\n", 'a' + i, word_count_table[i].count);
        }
    }

    return 0;
}