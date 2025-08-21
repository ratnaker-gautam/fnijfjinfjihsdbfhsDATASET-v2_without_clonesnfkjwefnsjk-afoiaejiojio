//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 100
#define WORD_LENGTH 50
typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}
int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];
    FILE *file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Could not open file\n");
        return 1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        toLowerCase(line);
        char *token = strtok(line, " ,.;:!?");
        while (token != NULL) {
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Max number of words reached. Exiting...\n");
                    return 1;
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " ,.;:!?");
        }
    }
    fclose(file);
    printf("\nWord\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
    return 0;
}