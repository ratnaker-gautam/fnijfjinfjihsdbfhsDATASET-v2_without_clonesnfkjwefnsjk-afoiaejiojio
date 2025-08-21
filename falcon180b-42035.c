//Falcon-180B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to read a line from a file and return its length
int read_line(FILE *file, char *buffer) {
    int length = 0;
    while (fgets(buffer + length, MAX_LINE_LENGTH - length, file)!= NULL) {
        length += strlen(buffer + length);
    }
    buffer[length] = '\0';
    return length;
}

// Function to write a line to a file
void write_line(FILE *file, const char *buffer) {
    fprintf(file, "%s\n", buffer);
}

// Function to reverse a string
void reverse_string(char *string) {
    int length = strlen(string);
    char *start = string;
    char *end = string + length - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Function to reverse the order of lines in a file
void reverse_file(FILE *file) {
    char buffer[MAX_LINE_LENGTH];
    int length;
    while ((length = read_line(file, buffer)) > 0) {
        reverse_string(buffer);
        write_line(file, buffer);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }
    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }
    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        fclose(input_file);
        return 1;
    }
    reverse_file(input_file);
    fclose(input_file);
    fclose(output_file);
    printf("File reversed successfully!\n");
    return 0;
}