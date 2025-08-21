//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 100

struct WordCount {
    char word[MAX_WORD_LEN];
    int count;
};

int main(int argc, char **argv) {
    FILE *fp;
    char ch;
    int word_count = 0;
    struct WordCount words[MAX_WORDS];

    // Open file for reading
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    // Read file and count words
    while ((ch = fgetc(fp))!= EOF) {
        if (isspace(ch)) {
            words[word_count].word[0] = '\0';
            words[word_count++].count = 1;
        } else {
            if (word_count >= MAX_WORDS) {
                printf("Error: Too many words in file\n");
                fclose(fp);
                return 1;
            }
            if (strlen(words[word_count].word) >= MAX_WORD_LEN) {
                printf("Error: Word is too long\n");
                fclose(fp);
                return 1;
            }
            strncat(words[word_count].word, &ch, 1);
        }
    }

    // Close file
    fclose(fp);

    // Sort words by frequency
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (words[j].count > words[i].count) {
                struct WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word count
    printf("Word\tFrequency\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}