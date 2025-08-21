//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_FIELDS 100
#define DELIMITER ','

typedef struct {
    char *name;
    char *value;
} field_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char *token;
    field_t fields[MAX_FIELDS];
    int num_fields = 0;

    if (argc!= 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        token = strtok(line, DELIMITER);
        while (token!= NULL) {
            if (num_fields >= MAX_FIELDS) {
                printf("Error: Too many fields\n");
                exit(1);
            }
            fields[num_fields].name = strdup(token);
            fields[num_fields].value = strdup("");
            num_fields++;
            token = strtok(NULL, DELIMITER);
        }
    }

    fclose(fp);

    printf("Name\tValue\n");
    for (int i = 0; i < num_fields; i++) {
        printf("%s\t%s\n", fields[i].name, fields[i].value);
    }

    for (int i = 0; i < num_fields; i++) {
        free(fields[i].name);
        free(fields[i].value);
    }

    return 0;
}