//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 1024
#define MAX_FIELDS 100

struct field {
    char name[MAX_FIELD_LENGTH];
    char value[MAX_FIELD_LENGTH];
};

int num_fields = 0;
struct field fields[MAX_FIELDS];

void add_field(char* name, char* value) {
    if (num_fields >= MAX_FIELDS) {
        printf("Error: Maximum number of fields reached.\n");
        exit(1);
    }

    strcpy(fields[num_fields].name, name);
    strcpy(fields[num_fields].value, value);

    num_fields++;
}

void print_fields() {
    for (int i = 0; i < num_fields; i++) {
        printf("%s: %s\n", fields[i].name, fields[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char* token;
    char* name;
    char* value;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        token = strtok(line, ":");
        name = strtok(NULL, ":");
        value = strtok(NULL, ":");

        if (name == NULL || value == NULL) {
            printf("Error: Invalid format.\n");
            exit(1);
        }

        add_field(name, value);
    }

    print_fields();

    return 0;
}