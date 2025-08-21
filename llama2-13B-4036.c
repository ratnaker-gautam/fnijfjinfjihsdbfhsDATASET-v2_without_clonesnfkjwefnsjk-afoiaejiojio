//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 10

// Function to get the number of words in a line
int get_num_words(char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
    }
    return i;
}

// Function to count the number of words in the input text
int count_words(char *text) {
    int num_words = 0;
    char *line = strtok(text, "\n");
    while (line != NULL) {
        num_words += get_num_words(line);
        line = strtok(NULL, "\n");
    }
    return num_words;
}

// Function to print the average word length
void print_avg_word_length(char *text) {
    int num_words = count_words(text);
    if (num_words == 0) {
        printf("No words found.\n");
        return;
    }
    int sum = 0;
    char *line = strtok(text, "\n");
    while (line != NULL) {
        sum += strlen(line);
        line = strtok(NULL, "\n");
    }
    float avg = (float)sum / num_words;
    printf("Average word length: %f\n", avg);
}

int main() {
    char text[MAX_LINE_LENGTH];
    printf("Enter a text: ");
    fgets(text, MAX_LINE_LENGTH, stdin);
    print_avg_word_length(text);
    return 0;
}