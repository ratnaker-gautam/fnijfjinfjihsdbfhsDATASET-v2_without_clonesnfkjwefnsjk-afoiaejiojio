//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

char line[MAX_LINE_LENGTH];
int line_length;
char *words[MAX_WORD_LENGTH];
int num_words;

void split_line(char *line, char **words) {
    int i = 0;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        words[i++] = word;
        word = strtok(NULL, " ");
    }
    words[i] = NULL;
}

int main() {
    printf("Enter a line of text: ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    line_length = strlen(line);
    split_line(line, words);
    num_words = 0;

    // Count the number of words
    for (int i = 0; words[i]!= NULL; i++) {
        num_words++;
    }

    // Reverse the order of the words
    for (int i = 0; i < num_words / 2; i++) {
        char *temp = words[i];
        words[i] = words[num_words - i - 1];
        words[num_words - i - 1] = temp;
    }

    // Print the reversed line
    printf("Reversed line: ");
    for (int i = 0; words[i]!= NULL; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    return 0;
}