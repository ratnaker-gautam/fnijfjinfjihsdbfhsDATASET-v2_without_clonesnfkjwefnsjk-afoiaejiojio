//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 1000
#define MAX_FIELDS 10
#define MAX_FIELD_LEN 100

typedef struct {
    char *name;
    char *value;
} field_t;

typedef struct {
    int num_fields;
    field_t fields[MAX_FIELDS];
} resume_t;

int num_resumes = 0;
resume_t resumes[MAX_RESUMES];

void add_field(resume_t *resume, char *name, char *value) {
    if (resume->num_fields >= MAX_FIELDS) {
        printf("Error: Too many fields for resume.\n");
        return;
    }

    field_t *field = &resume->fields[resume->num_fields];
    field->name = strdup(name);
    field->value = strdup(value);
    resume->num_fields++;
}

int main() {
    char line[MAX_FIELD_LEN];
    char *token;
    int resume_index = 0;

    while (fgets(line, MAX_FIELD_LEN, stdin)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            printf("Error: Invalid line format.\n");
            continue;
        }

        add_field(&resumes[resume_index], token, strtok(NULL, ":"));
        resume_index++;
    }

    return 0;
}