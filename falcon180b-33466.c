//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

// Function to count the number of words in a line
int count_words(char *line) {
    int count = 0;
    char *word;
    char *start = line;
    while (*start) {
        if (isspace(*start)) { // If the character is a space, we've reached the end of a word
            count++;
            while (isspace(*start)) { // Skip any additional spaces
                start++;
            }
        } else { // If the character is not a space, we're still in the middle of a word
            word = start;
            while (!isspace(*start)) { // Skip any non-space characters
                start++;
            }
            *start = '\0'; // Terminate the word string
            count++;
        }
    }
    return count;
}

// Function to print the line with each word on a new line
void print_line(char *line) {
    char *word;
    char *start = line;
    while (*start) {
        if (isspace(*start)) { // If the character is a space, we've reached the end of a word
            printf("%s\n", start); // Print the word
            while (isspace(*start)) { // Skip any additional spaces
                start++;
            }
        } else { // If the character is not a space, we're still in the middle of a word
            word = start;
            while (!isspace(*start)) { // Skip any non-space characters
                start++;
            }
            *start = '\0'; // Terminate the word string
            printf("%s\n", word); // Print the word
        }
    }
}

// Function to print the total number of words in the file
void print_total(int total) {
    printf("Total number of words: %d\n", total);
}

// Main function
int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LEN];
    int total_words = 0;

    // Open the file in read mode
    file = fopen(argv[1], "r");
    if (!file) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read each line and count the number of words
    while (fgets(line, MAX_LINE_LEN, file)) {
        total_words += count_words(line);
    }

    // Print the total number of words
    print_total(total_words);

    // Close the file
    fclose(file);

    return 0;
}