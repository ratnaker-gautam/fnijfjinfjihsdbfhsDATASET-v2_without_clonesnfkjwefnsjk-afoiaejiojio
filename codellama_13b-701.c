//Code Llama-13B DATASET v1.0 Category: File handling ; Style: artistic
/*
 * Artistic File Handling Program
 *
 * This program is a unique example of file handling in C. It
 * demonstrates how to read and write files in a creative way.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *filename = "artistic_file.txt";

    /* Open the file for reading */
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    /* Read the first line of the file */
    if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
        perror("Error reading file");
        exit(1);
    }

    /* Print the first line of the file */
    printf("%s", line);

    /* Read and print the next line of the file */
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        printf("%s", line);
    }

    /* Close the file */
    fclose(fp);

    /* Open the file for writing */
    fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    /* Write some lines to the file */
    fprintf(fp, "This is the first line of the file.\n");
    fprintf(fp, "This is the second line of the file.\n");
    fprintf(fp, "This is the third line of the file.\n");

    /* Close the file */
    fclose(fp);

    return 0;
}