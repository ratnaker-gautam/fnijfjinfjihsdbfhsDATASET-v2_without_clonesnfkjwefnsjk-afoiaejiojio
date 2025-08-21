//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_NAME_LEN 64
#define MAX_VALUE_LEN 256

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} field_t;

typedef struct {
    int num_fields;
    field_t fields[MAX_LINE_LEN];
} line_t;

void init_line(line_t* line) {
    line->num_fields = 0;
}

void add_field(line_t* line, const char* name, const char* value) {
    if (line->num_fields >= MAX_LINE_LEN) {
        printf("Error: Too many fields in line\n");
        exit(1);
    }

    strncpy(line->fields[line->num_fields].name, name, MAX_NAME_LEN);
    strncpy(line->fields[line->num_fields].value, value, MAX_VALUE_LEN);

    line->num_fields++;
}

void print_line(const line_t* line) {
    printf("Line has %d fields:\n", line->num_fields);
    for (int i = 0; i < line->num_fields; i++) {
        printf("  Name: %s\n", line->fields[i].name);
        printf("  Value: %s\n", line->fields[i].value);
    }
}

int main() {
    line_t line;
    init_line(&line);

    char buffer[MAX_LINE_LEN];
    while (fgets(buffer, MAX_LINE_LEN, stdin)!= NULL) {
        char* token = strtok(buffer, ":");
        while (token!= NULL) {
            char* name = strtok(token, ",");
            char* value = strtok(NULL, ",");

            if (name == NULL || value == NULL) {
                printf("Error: Invalid field format\n");
                exit(1);
            }

            add_field(&line, name, value);

            token = strtok(NULL, ":");
        }
    }

    print_line(&line);

    return 0;
}