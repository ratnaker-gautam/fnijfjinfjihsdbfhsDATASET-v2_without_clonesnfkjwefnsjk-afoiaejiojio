//Code Llama-13B DATASET v1.0 Category: HTML beautifier ; Style: portable
/*
* HTML beautifier example program
*
* Written by [Your Name]
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *tag;
    char *content;
    int line_num = 1;

    // Check for input file
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Open input file
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    // Read lines from input file
    while (fgets(line, MAX_LINE_LEN, fp) != NULL) {
        // Check for end of file
        if (feof(fp)) {
            break;
        }

        // Check for HTML tag
        tag = strtok(line, ">");
        if (tag != NULL) {
            // Check for content
            content = strtok(NULL, "<");
            if (content != NULL) {
                // Print line number and content
                printf("%d: %s\n", line_num, content);
            }
        }

        // Increment line number
        line_num++;
    }

    // Close input file
    fclose(fp);

    return 0;
}