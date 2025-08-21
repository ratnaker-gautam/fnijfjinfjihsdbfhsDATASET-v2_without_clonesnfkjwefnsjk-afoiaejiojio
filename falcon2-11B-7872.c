//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
    // Check if there is an input file
    if(argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Open the input file
    FILE *fp = fopen(argv[1], "r");
    if(fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Read the file line by line
    char line[256];
    while(fgets(line, sizeof(line), fp)!= NULL) {
        // Remove the trailing newline character
        line[strcspn(line, "\n")] = '\0';

        // Check if the line is empty
        if(strlen(line) == 0) {
            continue;
        }

        // Split the line into words
        char *words[256];
        char *token;
        char *word = strtok(line, " \t\n");
        int i = 0;
        while(word!= NULL) {
            words[i] = strdup(word);
            token = strtok(NULL, " \t\n");
            i++;
        }

        // Count the number of words in the line
        int word_count = i;

        // Print the line and the number of words
        printf("%s: %d\n", line, word_count);
    }

    // Close the file
    fclose(fp);

    return 0;
}