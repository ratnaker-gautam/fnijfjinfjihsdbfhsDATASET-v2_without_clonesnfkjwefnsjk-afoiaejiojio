//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_FILE_NAME_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_file(char* file_name, WordCount* word_counts) {
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", file_name);
        exit(1);
    }

    char line[MAX_WORD_LEN];
    char* word = line;
    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        while (i < strlen(line) && isspace(line[i])) {
            i++;
        }
        if (i == strlen(line)) {
            continue;
        }
        while (i < strlen(line)) {
            if (isspace(line[i])) {
                line[i] = '\0';
                word = line;
                while (i < strlen(line)) {
                    if (!isspace(line[i])) {
                        strcat(word, &line[i]);
                        i++;
                    }
                }
                continue;
            }
            strcat(word, &line[i]);
            i++;
        }
        WordCount* current_word_count = word_counts;
        while (current_word_count->count!= 0) {
            if (strcmp(current_word_count->word, word) == 0) {
                current_word_count->count++;
                break;
            }
            current_word_count++;
        }
        if (current_word_count->count == 0) {
            strcpy(current_word_count->word, word);
            current_word_count->count = 1;
        }
    }

    fclose(file);
}

void print_word_counts(WordCount* word_counts) {
    WordCount* current_word_count = word_counts;
    while (current_word_count->count!= 0) {
        printf("%s: %d\n", current_word_count->word, current_word_count->count);
        current_word_count++;
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    WordCount word_counts[MAX_FILE_NAME_LEN];
    read_file(argv[1], word_counts);
    print_word_counts(word_counts);

    return 0;
}