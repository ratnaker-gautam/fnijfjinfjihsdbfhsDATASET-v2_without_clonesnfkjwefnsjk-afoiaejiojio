//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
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
        printf("Error: too many fields in resume.\n");
        exit(1);
    }

    field_t new_field = {.name = name,.value = value};
    resume->fields[resume->num_fields] = new_field;
    resume->num_fields++;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *token;
    resume_t resume = {0};

    printf("Enter your name:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);
    token = strtok(line, "\n");
    add_field(&resume, "name", token);

    printf("Enter your email:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);
    token = strtok(line, "\n");
    add_field(&resume, "email", token);

    printf("Enter your phone number:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);
    token = strtok(line, "\n");
    add_field(&resume, "phone", token);

    printf("Enter your address:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);
    token = strtok(line, "\n");
    add_field(&resume, "address", token);

    printf("Enter your education:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);
    token = strtok(line, "\n");
    add_field(&resume, "education", token);

    printf("Enter your work experience:\n");
    fgets(line, MAX_LINE_LENGTH, stdin);
    token = strtok(line, "\n");
    add_field(&resume, "work_experience", token);

    printf("Your resume:\n");
    for (int i = 0; i < resume.num_fields; i++) {
        printf("%s: %s\n", resume.fields[i].name, resume.fields[i].value);
    }

    return 0;
}