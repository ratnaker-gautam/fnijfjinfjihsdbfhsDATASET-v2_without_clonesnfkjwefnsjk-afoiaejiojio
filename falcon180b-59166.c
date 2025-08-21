//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_FILE_SIZE];
    char delimiter[] = ",.?!;:\"'()[]{}<>";
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;
    int i, j;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_FILE_SIZE, file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (strchr(delimiter, line[i])!= NULL) {
                line[i] = '\0';
            }
        }

        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])!= 0) {
                for (j = 0; j < num_words; j++) {
                    if (strcmp(line, word_counts[j].word) == 0) {
                        word_counts[j].count++;
                        break;
                    }
                }
                if (j == num_words) {
                    strcpy(word_counts[num_words].word, line);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}