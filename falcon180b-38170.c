//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int letter_count = 0;
    int vowel_count = 0;
    int consonant_count = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            strcpy(word, token);
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (isalpha(word[i])) {
                    if (isupper(word[i])) {
                        word[i] = tolower(word[i]);
                    }
                    if (isalpha(word[i])) {
                        if (word[i] == 'a' || word[i] == 'e' || word[i] == 'i' || word[i] == 'o' || word[i] == 'u') {
                            vowel_count++;
                        } else {
                            consonant_count++;
                        }
                    }
                }
            }
            word_count++;
            letter_count += strlen(word);
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    printf("Total words: %d\n", word_count);
    printf("Total letters: %d\n", letter_count);
    printf("Total vowels: %d\n", vowel_count);
    printf("Total consonants: %d\n", consonant_count);

    fclose(fp);
    return 0;
}