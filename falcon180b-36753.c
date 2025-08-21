//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: future-proof
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>
#define MAX_WORDS 1000000

typedef struct {
    char word[100];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    char ch;
    int i = 0;
    char text[1000000];
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            text[i++] = tolower(ch);
        }
    }
    text[i] = '\0';
    fclose(file);
    int word_count = 0;
    int max_word_count = 0;
    WordCount words[MAX_WORDS];
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        word_count++;
        if (word_count > MAX_WORDS) {
            printf("Error: Too many words\n");
            return 1;
        }
        int j;
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }
        if (j == MAX_WORDS) {
            strcpy(words[word_count - 1].word, word);
            words[word_count - 1].count = 1;
        }
        word = strtok(NULL, ",.?!;:");
    }
    printf("Total words: %d\n", word_count);
    for (int k = 0; k < word_count; k++) {
        printf("%s: %d\n", words[k].word, words[k].count);
    }
    return 0;
}