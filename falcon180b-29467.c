//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100
#define MAX_WORD_COUNT 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: no file specified.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 2;
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    int word_count = 0;
    WordCount word_list[MAX_WORD_COUNT];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;
        char *word = strtok(line, " \t\r\n\f\v,.?!;:");
        while (word!= NULL) {
            int word_length = strlen(word);
            if (word_length > 0 && word_length <= MAX_WORD_LENGTH) {
                word[word_length - 1] = '\0'; // remove punctuation
                if (isalpha(word[0])) {
                    for (int i = 0; i < word_count; i++) {
                        if (strcmp(word_list[i].word, word) == 0) {
                            word_list[i].count++;
                            break;
                        }
                    }
                    if (word_count < MAX_WORD_COUNT) {
                        strcpy(word_list[word_count].word, word);
                        word_list[word_count].count = 1;
                        word_count++;
                    }
                }
            }
            word = strtok(NULL, " \t\r\n\f\v,.?!;:");
        }
    }

    fclose(file);

    printf("Total words: %d\n", word_count);
    printf("Total lines: %d\n", line_count);

    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_list[i].word, word_list[i].count);
    }

    return 0;
}