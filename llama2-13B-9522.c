//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Global variables
const int MAX_FILE_SIZE = 10000;
const int MAX_STRING_LENGTH = 200;
const int NUM_OF_SAMPLES = 1000;

// Function to read a file and calculate its statistical properties
void read_file(const char *file_name, int *num_lines, int *avg_line_len, int *max_line_len, int *num_unique_words)
{
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_name);
        return;
    }
    
    // Calculate the number of lines in the file
    *num_lines = 0;
    for (int i = 0; i < MAX_FILE_SIZE; i++) {
        char line[MAX_STRING_LENGTH];
        if (fgets(line, MAX_STRING_LENGTH, file) == NULL) {
            break;
        }
        (*num_lines)++;
    }
    
    // Calculate the average line length
    *avg_line_len = 0;
    for (int i = 0; i < *num_lines; i++) {
        char line[MAX_STRING_LENGTH];
        if (fgets(line, MAX_STRING_LENGTH, file) == NULL) {
            break;
        }
        (*avg_line_len) += strlen(line);
    }
    (*avg_line_len) /= (*num_lines);
    
    // Calculate the maximum line length
    *max_line_len = 0;
    for (int i = 0; i < *num_lines; i++) {
        char line[MAX_STRING_LENGTH];
        if (fgets(line, MAX_STRING_LENGTH, file) == NULL) {
            break;
        }
        if (strlen(line) > *max_line_len) {
            *max_line_len = strlen(line);
        }
    }
    
    // Calculate the number of unique words in the file
    *num_unique_words = 0;
    for (int i = 0; i < *num_lines; i++) {
        char line[MAX_STRING_LENGTH];
        if (fgets(line, MAX_STRING_LENGTH, file) == NULL) {
            break;
        }
        char *word = strtok(line, " ");
        while (word != NULL) {
            (*num_unique_words)++;
            word = strtok(NULL, " ");
        }
    }
    
    fclose(file);
}

int main()
{
    srand(time(NULL));
    
    // Generate some random file names
    char file_name1[50];
    char file_name2[50];
    char file_name3[50];
    for (int i = 0; i < 3; i++) {
        sprintf(file_name1, "file_%d.txt", i);
        sprintf(file_name2, "file_%d.txt", i + 1);
        sprintf(file_name3, "file_%d.txt", i + 2);
    }
    
    // Read the files and calculate their statistical properties
    int num_lines1 = 0;
    int avg_line_len1 = 0;
    int max_line_len1 = 0;
    int num_unique_words1 = 0;
    read_file(file_name1, &num_lines1, &avg_line_len1, &max_line_len1, &num_unique_words1);
    
    int num_lines2 = 0;
    int avg_line_len2 = 0;
    int max_line_len2 = 0;
    int num_unique_words2 = 0;
    read_file(file_name2, &num_lines2, &avg_line_len2, &max_line_len2, &num_unique_words2);
    
    int num_lines3 = 0;
    int avg_line_len3 = 0;
    int max_line_len3 = 0;
    int num_unique_words3 = 0;
    read_file(file_name3, &num_lines3, &avg_line_len3, &max_line_len3, &num_unique_words3);
    
    // Print the statistical properties of the files
    printf("File 1:\n");
    printf("  Number of lines: %d\n", num_lines1);
    printf("  Average line length: %d\n", avg_line_len1);
    printf("  Maximum line length: %d\n", max_line_len1);
    printf("  Number of unique words: %d\n", num_unique_words1);
    
    printf("File 2:\n");
    printf("  Number of lines: %d\n", num_lines2);
    printf("  Average line length: %d\n", avg_line_len2);
    printf("  Maximum line length: %d\n", max_line_len2);
    printf("  Number of unique words: %d\n", num_unique_words2);
    
    printf("File 3:\n");
    printf("  Number of lines: %d\n", num_lines3);
    printf("  Average line length: %d\n", avg_line_len3);
    printf("  Maximum line length: %d\n", max_line_len3);
    printf("  Number of unique words: %d\n", num_unique_words3);
    
    return 0;
}