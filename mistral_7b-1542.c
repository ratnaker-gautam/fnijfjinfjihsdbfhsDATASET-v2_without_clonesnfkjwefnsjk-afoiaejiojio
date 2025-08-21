//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LEN 256
#define MAX_FIELDS 20
#define MAX_FIELD_LEN 50

typedef struct {
    char name[MAX_FIELD_LEN];
    int type;
    union {
        float fval;
        int ival;
        char strval[MAX_FIELD_LEN];
    } u;
} Field;

typedef struct {
    int num_fields;
    Field fields[MAX_FIELDS];
} Resume;

void parse_line(char *line, Resume *resume, int *current_field) {
    char *field_name, *field_value;
    int field_type;

    *current_field = 0;

    field_name = strtok(line, ":\t\n ");
    if (!field_name) return;

    strcpy(resume->fields[*current_field].name, field_name);

    field_type = 0;
    if (strlen(field_name) > 5 && strcmp(field_name + (strlen(field_name) - 4), "float")) field_type = 1;
    else if (strlen(field_name) > 4 && strcmp(field_name + (strlen(field_name) - 3), "int")) field_type = 2;

    resume->fields[*current_field].type = field_type;

    if (field_type) {
        field_value = strtok(NULL, "\t\n ");
        if (!field_value) {
            printf("Missing value for field: %s\n", resume->fields[*current_field].name);
            exit(EXIT_FAILURE);
        }

        if (field_type == 1) resume->fields[*current_field].u.fval = atof(field_value);
        else resume->fields[*current_field].u.ival = atoi(field_value);
    }

    *current_field += 1;
}

void parse_resume(char *filename, Resume *resume) {
    char line[MAX_LINE_LEN];
    int current_field = 0;

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp)) {
        parse_line(line, resume, &current_field);
    }

    fclose(fp);

    resume->num_fields = current_field;
}

int main(int argc, char **argv) {
    Resume r;

    if (argc < 2) {
        printf("Usage: %s <resume filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    parse_resume(argv[1], &r);

    printf("Parsed resume with %d fields:\n", r.num_fields);

    for (int i = 0; i < r.num_fields; ++i) {
        printf("%s: ", r.fields[i].name);

        switch (r.fields[i].type) {
            case 0: printf("String: %s\n", r.fields[i].u.strval); break;
            case 1: printf("Float: %.2f\n", r.fields[i].u.fval); break;
            case 2: printf("Integer: %d\n", r.fields[i].u.ival); break;
        }
    }

    return EXIT_SUCCESS;
}