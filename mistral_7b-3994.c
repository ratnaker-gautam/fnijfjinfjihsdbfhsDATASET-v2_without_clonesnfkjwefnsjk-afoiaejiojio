//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char word[50];
    int count;
} WordCount;

void process_line(char line[], WordCount words[]) {
    int i;
    char current_word[50];
    strcpy(current_word, "");

    for (i = 0; line[i]; i++) {
        if (isspace(line[i])) {
            if (strlen(current_word) > 0) {
                int j;
                for (j = 0; words[j].count > 0; j++) {
                    if (strcmp(words[j].word, current_word) == 0) {
                        words[j].count++;
                        break;
                    }
                }
                if (j == sizeof(WordCount) / sizeof(WordCount)) {
                    WordCount new_word;
                    strcpy(new_word.word, current_word);
                    new_word.count = 1;
                    for (j = 0; words[j].count > 0; j++) {
                        if (strcmp(words[j].word, current_word) > 0) {
                            memmove(&words[j + 1], &words[j], sizeof(WordCount) * (sizeof(WordCount) / sizeof(WordCount) - j));
                            break;
                        }
                    }
                    words[j] = new_word;
                }
                strcpy(current_word, "");
            }
        } else {
            strcat(current_word, &line[i]);
        }
    }

    if (strlen(current_word) > 0) {
        int j;
        for (j = 0; words[j].count > 0; j++) {
            if (strcmp(words[j].word, current_word) == 0) {
                words[j].count++;
                break;
            }
        }
        if (j == sizeof(WordCount) / sizeof(WordCount)) {
            WordCount new_word;
            strcpy(new_word.word, current_word);
            new_word.count = 1;
            for (j = 0; words[j].count > 0; j++) {
                if (strcmp(words[j].word, current_word) > 0) {
                    memmove(&words[j + 1], &words[j], sizeof(WordCount) * (sizeof(WordCount) / sizeof(WordCount) - j));
                    break;
                }
            }
            words[j] = new_word;
        }
    }
}

int main() {
    char line[1000];
    WordCount words[128];
    int i;

    for (i = 0; i < sizeof(WordCount) / sizeof(WordCount); i++) {
        words[i].count = 0;
    }

    while (fgets(line, sizeof(line), stdin) != NULL) {
        process_line(line, words);
    }

    for (i = 0; i < sizeof(WordCount) / sizeof(WordCount); i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}