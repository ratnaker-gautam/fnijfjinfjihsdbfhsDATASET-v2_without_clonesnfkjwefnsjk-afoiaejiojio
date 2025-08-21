//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELD_SIZE 1024

typedef struct {
    char name[MAX_FIELD_SIZE];
    char value[MAX_FIELD_SIZE];
} field_t;

typedef struct {
    int num_fields;
    field_t fields[10];
} resume_t;

int read_line(FILE *fp, char *line) {
    fgets(line, MAX_FIELD_SIZE, fp);
    return strlen(line);
}

int parse_field(char *line, field_t *field) {
    char *colon_pos = strchr(line, ':');
    if (colon_pos == NULL) {
        return 0;
    }
    strncpy(field->name, line, colon_pos - line);
    field->name[colon_pos - line] = '\0';
    strcpy(field->value, colon_pos + 1);
    return 1;
}

int add_field(resume_t *resume, field_t *field) {
    if (resume->num_fields >= 10) {
        return 0;
    }
    strcpy(resume->fields[resume->num_fields].name, field->name);
    strcpy(resume->fields[resume->num_fields].value, field->value);
    resume->num_fields++;
    return 1;
}

int main() {
    FILE *fp;
    char line[MAX_FIELD_SIZE];
    resume_t resume;
    int i;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open resume file.\n");
        exit(1);
    }

    resume.num_fields = 0;

    while (fgets(line, MAX_FIELD_SIZE, fp)!= NULL) {
        if (parse_field(line, &resume.fields[resume.num_fields])) {
            if (add_field(&resume, &resume.fields[resume.num_fields - 1])) {
                printf("Added field: %s = %s\n", resume.fields[resume.num_fields - 1].name, resume.fields[resume.num_fields - 1].value);
            }
        }
    }

    fclose(fp);

    printf("Resume parsed successfully.\n");

    for (i = 0; i < resume.num_fields; i++) {
        printf("Field %d:\n", i + 1);
        printf("Name: %s\n", resume.fields[i].name);
        printf("Value: %s\n", resume.fields[i].value);
    }

    return 0;
}