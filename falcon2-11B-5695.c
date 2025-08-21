//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file '%s'\n", argv[1]);
        return 2;
    }

    char line[1000];
    char word[1000];
    int word_length = 0;
    int word_count = 0;
    int word_freq[26];
    int word_freq_count = 0;

    while (fgets(line, sizeof(line), fp)) {
        word_length = 0;
        word_count = 0;
        word_freq_count = 0;

        for (int i = 0; line[i]!= '\0'; i++) {
            if (isalpha(line[i])) {
                word_length++;
                word[word_length] = tolower(line[i]);
                word[word_length] += word_length;
            } else if (isspace(line[i])) {
                word[word_length] = '\0';

                if (word_length >= 3) {
                    word_freq_count = 0;

                    for (int j = 0; j < 26; j++) {
                        word_freq[j] = 0;
                    }

                    for (int j = 0; j < word_length; j++) {
                        word_freq[word[j] - 'a']++;
                        word_freq_count++;
                    }

                    if (word_freq_count > 0) {
                        printf("%s: %d\n", word, word_freq_count);
                        word_freq_count = 0;
                    }
                }

                word_length = 0;
                word[word_length] = '\0';
            }
        }
    }

    fclose(fp);

    return 0;
}