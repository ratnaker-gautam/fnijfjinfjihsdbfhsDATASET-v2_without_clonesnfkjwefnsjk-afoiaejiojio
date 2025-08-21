//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 64
#define MAX_VALUE_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} field_t;

typedef struct {
    int num_fields;
    field_t fields[10];
} resume_t;

int parse_line(char* line, field_t* field) {
    char* name_start = strchr(line, ':');
    if (name_start == NULL) {
        return -1;
    }
    *name_start = '\0';
    strncpy(field->name, line, MAX_NAME_LENGTH);
    field->name[MAX_NAME_LENGTH - 1] = '\0';
    strncpy(field->value, name_start + 1, MAX_VALUE_LENGTH);
    field->value[MAX_VALUE_LENGTH - 1] = '\0';
    return 0;
}

int parse_resume(FILE* fp, resume_t* resume) {
    char line[MAX_LINE_LENGTH];
    int num_fields = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (num_fields == 10) {
            break;
        }
        field_t field;
        if (parse_line(line, &field) == 0) {
            strncpy(resume->fields[num_fields].name, field.name, MAX_NAME_LENGTH);
            strncpy(resume->fields[num_fields].value, field.value, MAX_VALUE_LENGTH);
            num_fields++;
        }
    }
    return num_fields;
}

void print_resume(resume_t* resume) {
    printf("Name: %s\n", resume->fields[0].value);
    printf("Email: %s\n", resume->fields[1].value);
    printf("Phone: %s\n", resume->fields[2].value);
    printf("Address: %s\n", resume->fields[3].value);
    printf("Objective: %s\n", resume->fields[4].value);
    printf("Education:\n");
    printf("- %s: %s\n", resume->fields[5].name, resume->fields[5].value);
    printf("Skills:\n");
    for (int i = 6; i < 10; i++) {
        printf("- %s\n", resume->fields[i].value);
    }
}

int main() {
    FILE* fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }
    resume_t resume;
    int num_fields = parse_resume(fp, &resume);
    if (num_fields == 0) {
        printf("Invalid resume format.\n");
        return 1;
    }
    print_resume(&resume);
    fclose(fp);
    return 0;
}