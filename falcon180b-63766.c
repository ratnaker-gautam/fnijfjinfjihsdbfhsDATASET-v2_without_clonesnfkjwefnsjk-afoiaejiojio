//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 100

typedef struct {
    char *name;
    char *value;
} field_t;

typedef struct {
    int num_fields;
    field_t fields[MAX_NUM_FIELDS];
} resume_t;

void add_field(resume_t *resume, char *name, char *value) {
    if (resume->num_fields >= MAX_NUM_FIELDS) {
        printf("Error: Maximum number of fields reached.\n");
        return;
    }

    field_t *field = &resume->fields[resume->num_fields];
    field->name = strdup(name);
    field->value = strdup(value);

    resume->num_fields++;
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    resume_t resume;

    file = fopen("romeo_and_juliet.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    resume.num_fields = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",");
        while (token!= NULL) {
            char *name = strtok(token, ":");
            char *value = strtok(NULL, ":");

            if (name!= NULL && value!= NULL) {
                add_field(&resume, name, value);
            }

            token = strtok(NULL, ",");
        }
    }

    fclose(file);

    printf("Romeo and Juliet Resume:\n");
    printf("------------------------\n");

    for (int i = 0; i < resume.num_fields; i++) {
        printf("%s: %s\n", resume.fields[i].name, resume.fields[i].value);
    }

    return 0;
}