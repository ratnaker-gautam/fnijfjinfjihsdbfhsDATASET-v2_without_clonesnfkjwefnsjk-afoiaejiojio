//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 100
#define MAX_FIELD_LENGTH 100

typedef struct {
    char *name;
    int length;
} Field;

typedef struct {
    int num_fields;
    Field fields[MAX_FIELDS];
} Metadata;

void parse_metadata(char *metadata, Metadata *result) {
    char *token;
    char *delim = ",";
    int num_fields = 0;
    char *line = strdup(metadata);

    // Remove leading/trailing whitespace
    line[strcspn(line, "\r\n")] = '\0';
    line = line + strspn(line, " \t\r\n");

    // Split line into fields
    token = strtok(line, delim);
    while (token!= NULL) {
        if (num_fields >= MAX_FIELDS) {
            printf("Error: Too many fields in metadata\n");
            exit(1);
        }
        result->fields[num_fields].name = strdup(token);
        result->fields[num_fields].length = strlen(token);
        num_fields++;
        token = strtok(NULL, delim);
    }
    result->num_fields = num_fields;
}

void print_metadata(Metadata *metadata) {
    int i;
    for (i = 0; i < metadata->num_fields; i++) {
        printf("%s: %d\n", metadata->fields[i].name, metadata->fields[i].length);
    }
}

int main() {
    char *metadata = "Name,Age,Gender";
    Metadata result;

    parse_metadata(metadata, &result);
    print_metadata(&result);

    return 0;
}