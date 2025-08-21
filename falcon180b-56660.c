//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

typedef struct {
    char* name;
    char* value;
} field_t;

typedef struct {
    field_t fields[MAX_NUM_FIELDS];
    int num_fields;
} resume_t;

void init_field(field_t* field) {
    field->name = NULL;
    field->value = NULL;
}

void init_resume(resume_t* resume) {
    int i;
    for (i = 0; i < MAX_NUM_FIELDS; i++) {
        init_field(&resume->fields[i]);
    }
    resume->num_fields = 0;
}

void free_field(field_t* field) {
    if (field->name!= NULL) {
        free(field->name);
    }
    if (field->value!= NULL) {
        free(field->value);
    }
}

void free_resume(resume_t* resume) {
    int i;
    for (i = 0; i < MAX_NUM_FIELDS; i++) {
        free_field(&resume->fields[i]);
    }
}

int parse_line(char* line, field_t* field) {
    char* name_start = strchr(line, ':');
    if (name_start == NULL) {
        return 0;
    }
    *name_start = '\0';
    field->name = strdup(line);
    field->value = strdup(name_start + 1);
    return 1;
}

int find_field(resume_t* resume, char* name) {
    int i;
    for (i = 0; i < resume->num_fields; i++) {
        if (strcmp(resume->fields[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    FILE* fp;
    char line[MAX_LINE_LENGTH];
    resume_t resume;
    init_resume(&resume);

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (parse_line(line, &resume.fields[resume.num_fields])) {
            resume.num_fields++;
        }
    }

    fclose(fp);

    // Example usage
    int education_index = find_field(&resume, "Education");
    if (education_index!= -1) {
        printf("Education: %s\n", resume.fields[education_index].value);
    }

    free_resume(&resume);
    return 0;
}