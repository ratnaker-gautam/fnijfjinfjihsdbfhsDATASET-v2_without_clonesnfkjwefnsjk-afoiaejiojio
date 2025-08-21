//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

/* Function prototypes */
void handle_error(char *message);
void read_file(FILE *fp, char *buffer);
void reverse_string(char *str);

int main(int argc, char *argv[]) {
    FILE *fp;
    char filename[MAX_LINE_LENGTH];
    char buffer[MAX_LINE_LENGTH];

    /* Get filename from user */
    printf("Enter filename: ");
    fgets(filename, MAX_LINE_LENGTH, stdin);
    filename[strcspn(filename, "\n")] = '\0';

    /* Open file for reading */
    fp = fopen(filename, "r");

    if (fp == NULL) {
        handle_error("Error opening file");
    }

    /* Read file into buffer */
    read_file(fp, buffer);

    /* Close file */
    fclose(fp);

    /* Reverse string */
    reverse_string(buffer);

    /* Print reversed string */
    printf("Reversed string: %s\n", buffer);

    return 0;
}

/* Handle error and exit program */
void handle_error(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

/* Read file into buffer */
void read_file(FILE *fp, char *buffer) {
    int ch;
    int index = 0;

    while ((ch = fgetc(fp))!= EOF) {
        buffer[index++] = ch;
    }

    buffer[index] = '\0';
}

/* Reverse string */
void reverse_string(char *str) {
    int i = 0;
    int j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;

        i++;
        j--;
    }
}