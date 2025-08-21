//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

int main(void)
{
    // Declare variables
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int line_count = 0;
    int word_count = 0;
    int char_count = 0;

    // Open file
    fp = fopen("input.txt", "r");
    if (fp == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }

    // Read lines from file
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL)
    {
        line_count++;

        // Split line into words
        char *p = strtok(line, " \t\n");
        while (p != NULL)
        {
            word_count++;

            // Count characters in word
            int i = 0;
            while (p[i] != '\0')
            {
                char_count++;
                i++;
            }

            // Get next word
            p = strtok(NULL, " \t\n");
        }
    }

    // Close file
    fclose(fp);

    // Print results
    printf("Line count: %d\n", line_count);
    printf("Word count: %d\n", word_count);
    printf("Character count: %d\n", char_count);

    return 0;
}