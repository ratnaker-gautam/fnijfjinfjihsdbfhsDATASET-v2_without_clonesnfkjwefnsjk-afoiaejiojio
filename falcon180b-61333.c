//Falcon-180B DATASET v1.0 Category: Error handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *token;
    int count = 0;
    int i;
    char *delimiters = " \t\n\r\f\v";

    // Open the file for reading
    fp = fopen("romantic_error_handling.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    // Read each line of the file
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        count++;
        // Remove any leading or trailing white space
        line[strcspn(line, "\r\n")] = '\0';
        // Convert all characters to lowercase
        for (i = 0; line[i]!= '\0'; i++) {
            line[i] = tolower(line[i]);
        }
        // Count the number of words in the line
        token = strtok(line, delimiters);
        while (token!= NULL) {
            printf("Line %d contains %d words.\n", count, count_words(token));
            token = strtok(NULL, delimiters);
        }
    }

    // Close the file
    fclose(fp);

    return 0;
}

// Function to count the number of words in a string
int count_words(char *str) {
    int count = 0;
    char *token;
    token = strtok(str, " \t\n\r\f\v");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " \t\n\r\f\v");
    }
    return count;
}