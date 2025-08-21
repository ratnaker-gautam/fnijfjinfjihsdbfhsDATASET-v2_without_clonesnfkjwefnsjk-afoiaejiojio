//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_ROWS 100

typedef struct {
    char *name;
    char *address;
    char *email;
} person;

int parse_line(const char *line, int *row, person *person) {
    char *name = strtok(line, ",");
    char *address = strtok(NULL, ",");
    char *email = strtok(NULL, ",");

    if (name == NULL || address == NULL || email == NULL) {
        return -1;
    }

    strncpy(person->name, name, MAX_LINE_LENGTH);
    strncpy(person->address, address, MAX_LINE_LENGTH);
    strncpy(person->email, email, MAX_LINE_LENGTH);

    (*row)++;

    return 0;
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int rows = 0;
    person person_array[MAX_ROWS];

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (parse_line(line, &rows, &person_array[rows])) {
            printf("Invalid line: %s\n", line);
            continue;
        }
    }

    printf("Parsed %d lines\n", rows);

    fclose(fp);

    return 0;
}