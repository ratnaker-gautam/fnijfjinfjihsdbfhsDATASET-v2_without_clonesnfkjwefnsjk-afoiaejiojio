//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORD_LENGTH 10
#define MAX_DICT_SIZE 10000

int dict[MAX_DICT_SIZE];
int dict_size;

void add_word(char* word) {
    int index = 0;
    while (word[index] != '\0') {
        dict[index] = word[index];
        index++;
    }
    dict[index] = '\0';
    dict_size++;
}

int check_word(char* word) {
    int index = 0;
    while (word[index] != '\0') {
        if (dict[index] != word[index]) {
            return 0;
        }
        index++;
    }
    return 1;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        char* start = line;
        char* end = line;
        while (start != NULL) {
            start = strtok(start, " ");
            if (start != NULL) {
                strcpy(word, start);
                if (!check_word(word)) {
                    printf("Spam detected: %s\n", word);
                    break;
                }
                start = strtok(NULL, " ");
            }
        }
    }
    return 0;
}