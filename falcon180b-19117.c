//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

// Function to remove punctuation from a string
void remove_punctuation(char* str) {
    int i, j;
    for (i = 0, j = 0; str[i]!= '\0'; i++) {
        if (!isalnum(str[i])) {
            continue;
        }
        str[j++] = tolower(str[i]);
    }
    str[j] = '\0';
}

// Function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    char* word_start = str;
    while (*word_start!= '\0') {
        if (isalnum(*word_start)) {
            count++;
        }
        while (*word_start!= '\0' &&!isalnum(*word_start)) {
            word_start++;
        }
    }
    return count;
}

// Function to print the usage instructions
void print_usage() {
    printf("Usage:./ebook_reader [filename]\n");
}

// Function to read the ebook file and display its contents
void read_ebook(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        remove_punctuation(line);
        int word_count = count_words(line);
        printf("%d words in this line:\n", word_count);
        char* word_start = strtok(line, " ");
        while (word_start!= NULL) {
            printf("%s\n", word_start);
            word_start = strtok(NULL, " ");
        }
        printf("\n");
    }
    fclose(fp);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        print_usage();
        return 1;
    }
    read_ebook(argv[1]);
    return 0;
}