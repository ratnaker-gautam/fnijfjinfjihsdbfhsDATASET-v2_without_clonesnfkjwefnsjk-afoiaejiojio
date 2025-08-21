//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LENGTH 64

void print_usage() {
    printf("Usage:./binary_converter <input_file>\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char num_str[MAX_NUM_LENGTH];
    char binary_str[MAX_NUM_LENGTH * 2 + 1];

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (isdigit(token[0])) {
                strcpy(num_str, token);
                break;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }

        if (num_str[0] == '\0') { // No number found in line
            continue;
        }

        int num = atoi(num_str);
        sprintf(binary_str, "%b", num); // Convert decimal to binary

        printf("%s -> %s\n", num_str, binary_str);
    }

    fclose(input_file);
    return 0;
}