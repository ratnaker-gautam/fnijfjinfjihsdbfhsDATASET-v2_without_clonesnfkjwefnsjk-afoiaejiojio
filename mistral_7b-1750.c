//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <alloca.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 20
#define MAX_FIELD_LENGTH 128

typedef struct {
    char field_name[MAX_FIELD_LENGTH];
    char *field_value;
    int field_index;
} Field;

typedef struct {
    Field fields[MAX_FIELDS];
    int num_fields;
} Resume;

void parse_line(char *line, Resume *resume) {
    char *token = strtok(line, ": ");
    if (token == NULL) {
        return;
    }

    int field_index = resume->num_fields;
    Field *field = &resume->fields[field_index];
    strcpy(field->field_name, token);

    token = strtok(NULL, "\n");
    if (token != NULL) {
        size_t len = strlen(token) + 1;
        field->field_value = alloca(len);
        strcpy(field->field_value, token);
        resume->num_fields++;
    }
}

bool parse_resume(char *resume_text, Resume *resume) {
    resume->num_fields = 0;

    char line[MAX_LINE_LENGTH];
    bool success = true;

    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        if (strlen(line) > 0 && line[strlen(line) - 1] == '\n') {
            line[strlen(line) - 1] = '\0';
        }

        parse_line(line, resume);

        if (resume->num_fields > MAX_FIELDS) {
            printf("Too many fields in resume\n");
            success = false;
            break;
        }
    }

    if (feof(stdin)) {
        if (resume->num_fields > 0) {
            printf("Successfully parsed resume with %d fields\n", resume->num_fields);
        } else {
            printf("Empty resume\n");
            success = false;
        }
    } else {
        printf("Error reading resume\n");
        success = false;
    }

    return success;
}

int main() {
    Resume resume;
    char resume_text[MAX_LINE_LENGTH];

    printf("Enter resume text:\n");
    fgets(resume_text, MAX_LINE_LENGTH, stdin);

    bool success = parse_resume(resume_text, &resume);
    if (!success) {
        return 1;
    }

    printf("Parsed resume:\n");
    for (int i = 0; i < resume.num_fields; i++) {
        printf("%s: %s\n", resume.fields[i].field_name, resume.fields[i].field_value);
    }

    for (int i = 0; i < resume.num_fields; i++) {
        free(resume.fields[i].field_value);
    }

    return 0;
}