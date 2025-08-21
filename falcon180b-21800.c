//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

// Define the maximum number of words to store
#define MAX_WORDS 10000

// Define the structure for each word
typedef struct {
    char word[50];
    int frequency;
} Word;

// Function to read the input file
void read_file(FILE* input_file, Word* words) {
    char ch;
    int i = 0;
    while ((ch = fgetc(input_file))!= EOF) {
        if (isalpha(ch)) {
            words[i].word[0] = tolower(ch);
            words[i].word[1] = '\0';
            words[i].frequency = 1;
            i++;
        } else if (isspace(ch)) {
            if (i < MAX_WORDS) {
                words[i].word[0] = '\0';
                words[i].frequency = 1;
                i++;
            }
        }
    }
}

// Function to print the word frequency table
void print_table(Word* words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

// Function to sort the words alphabetically
void sort_words(Word* words) {
    int i, j;
    char temp[50];
    for (i = 0; i < MAX_WORDS; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                strcpy(temp, words[i].word);
                strcpy(words[i].word, words[j].word);
                strcpy(words[j].word, temp);
                words[i].frequency ^= words[j].frequency;
                words[j].frequency ^= words[i].frequency;
                words[i].frequency ^= words[j].frequency;
            }
        }
    }
}

// Main function
int main() {
    FILE* input_file;
    Word words[MAX_WORDS];
    
    // Open the input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }
    
    // Read the input file
    read_file(input_file, words);
    
    // Sort the words alphabetically
    sort_words(words);
    
    // Print the word frequency table
    printf("Word Frequency Table:\n");
    print_table(words);
    
    // Close the input file
    fclose(input_file);
    
    return 0;
}