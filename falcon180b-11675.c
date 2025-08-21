//Falcon-180B DATASET v1.0 Category: Data mining ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 100
#define MAX_WORDS 1000

// Structure for each row of data
typedef struct {
    char **words;
    int num_words;
} Row;

// Function to read in data from a file
void read_data(FILE *fp, Row *rows, int *num_rows) {
    char line[MAX_COLS];
    char *word;
    int i = 0;

    // Read in each line of data
    while (fgets(line, MAX_COLS, fp)!= NULL) {
        // Count the number of words in the line
        int num_words = 0;
        char *p = strtok(line, " ");
        while (p!= NULL) {
            num_words++;
            p = strtok(NULL, " ");
        }

        // Allocate memory for the words in the row
        rows[i].words = (char **)malloc(num_words * sizeof(char *));
        rows[i].num_words = num_words;

        // Read in the words for the row
        p = strtok(line, " ");
        int j = 0;
        while (p!= NULL) {
            rows[i].words[j] = (char *)malloc((strlen(p) + 1) * sizeof(char));
            strcpy(rows[i].words[j], p);
            j++;
            p = strtok(NULL, " ");
        }

        // Increment the row counter
        i++;
    }

    // Set the number of rows read
    *num_rows = i;
}

// Function to print out the data in a row
void print_row(Row row) {
    int i;
    for (i = 0; i < row.num_words; i++) {
        printf("%s ", row.words[i]);
    }
    printf("\n");
}

// Function to free the memory used by a row
void free_row(Row row) {
    int i;
    for (i = 0; i < row.num_words; i++) {
        free(row.words[i]);
    }
    free(row.words);
}

// Function to perform word frequency analysis on the data
void word_frequency(Row *rows, int num_rows, char *word) {
    int i, j;
    int word_count = 0;

    // Loop through each row
    for (i = 0; i < num_rows; i++) {
        // Loop through each word in the row
        for (j = 0; j < rows[i].num_words; j++) {
            // Compare the word with the search word
            if (strcmp(rows[i].words[j], word) == 0) {
                // Increment the word count
                word_count++;
                break;
            }
        }
    }

    // Print the word count
    printf("The word '%s' appears %d times in the data.\n", word, word_count);
}

int main() {
    FILE *fp;
    Row rows[MAX_ROWS];
    int num_rows = 0;

    // Open the data file
    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open data file.\n");
        return 1;
    }

    // Read in the data from the file
    read_data(fp, rows, &num_rows);

    // Print out the data for each row
    printf("Data:\n");
    for (int i = 0; i < num_rows; i++) {
        print_row(rows[i]);
    }

    // Perform word frequency analysis
    char word[MAX_COLS];
    printf("\nEnter a word to search for: ");
    scanf("%s", word);
    word_frequency(rows, num_rows, word);

    // Free the memory used by the rows
    for (int i = 0; i < num_rows; i++) {
        free_row(rows[i]);
    }

    // Close the data file
    fclose(fp);

    return 0;
}