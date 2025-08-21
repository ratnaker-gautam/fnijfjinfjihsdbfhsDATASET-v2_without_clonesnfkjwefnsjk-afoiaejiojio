//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

// Function to remove leading and trailing whitespace from a string
void trim(char* str) {
    char* end;
    while (isspace(*str)) {
        str++;
    }
    if (*str == 0) {
        *str = '\0';
        return;
    }
    end = str + strlen(str) - 1;
    while (isspace(*end)) {
        end--;
        *end = '\0';
    }
}

// Function to parse a CSV line into fields
int parse_line(char* line, char** fields) {
    int num_fields = 0;
    char* token = strtok(line, ",");
    while (token!= NULL) {
        trim(token);
        fields[num_fields++] = token;
        token = strtok(NULL, ",");
    }
    return num_fields;
}

// Function to read a CSV file and print its contents
void read_csv_file(FILE* file) {
    char line[MAX_LINE_SIZE];
    char* fields[100];
    int num_fields;
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_fields = parse_line(line, fields);
        for (int i = 0; i < num_fields; i++) {
            printf("%s ", fields[i]);
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }
    read_csv_file(file);
    fclose(file);
    return 0;
}