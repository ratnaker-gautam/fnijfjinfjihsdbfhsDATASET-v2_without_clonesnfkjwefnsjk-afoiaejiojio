//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_CHAR_VALUE 256

// Function to calculate the checksum of a string
int calculate_checksum(char* str) {
    int checksum = 0;
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        checksum += tolower(str[i]);
    }
    return checksum % MAX_CHAR_VALUE;
}

// Function to read input from a file
void read_input(FILE* file, char* str) {
    char ch;
    int len = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (len >= MAX_LINE_LENGTH - 1) {
            printf("Error: Input line too long.\n");
            exit(1);
        }
        str[len++] = ch;
    }
    str[len] = '\0';
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char input[MAX_LINE_LENGTH];
    while (fgets(input, MAX_LINE_LENGTH, file)!= NULL) {
        int checksum = calculate_checksum(input);
        printf("Checksum of \"%s\": %d\n", input, checksum);
    }

    fclose(file);
    return 0;
}