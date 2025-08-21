//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_FIELD_SIZE 1024
#define DELIMITER ','

// Function to remove leading/trailing spaces from a string
void trim(char* str) {
    char* end;
    if (strlen(str) == 0)
        return;
    end = str + strlen(str) - 1;
    while (isspace(*end))
        end--;
    *(end + 1) = '\0';
    while (isspace(*str))
        str++;
}

// Function to split a line into fields based on the delimiter
int split_line(char* line, char* fields[], int max_fields) {
    int count = 0;
    char* token = strtok(line, DELIMITER);
    while (token!= NULL && count < max_fields) {
        fields[count] = strdup(token);
        count++;
        token = strtok(NULL, DELIMITER);
    }
    return count;
}

// Function to read a CSV file and print its contents
void read_csv_file(FILE* fp, int print_headers) {
    char line[MAX_LINE_SIZE];
    char* fields[MAX_FIELD_SIZE];
    int num_fields;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        if (print_headers && num_fields == 0) {
            num_fields = split_line(line, fields, MAX_FIELD_SIZE);
            for (int i = 0; i < num_fields; i++) {
                printf("%s\t", fields[i]);
            }
            printf("\n");
        } else {
            num_fields = split_line(line, fields, MAX_FIELD_SIZE);
            for (int i = 0; i < num_fields; i++) {
                printf("%s\t", fields[i]);
            }
            printf("\n");
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    read_csv_file(fp, 1);

    fclose(fp);
    return 0;
}