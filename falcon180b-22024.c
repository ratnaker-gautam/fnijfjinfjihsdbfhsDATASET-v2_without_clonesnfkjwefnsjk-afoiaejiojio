//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUME_SIZE 1000
#define MAX_FIELD_SIZE 100
#define MAX_NUM_FIELDS 10

struct field {
    char name[MAX_FIELD_SIZE];
    char value[MAX_FIELD_SIZE];
};

struct resume {
    int num_fields;
    struct field fields[MAX_NUM_FIELDS];
};

void add_field(struct resume* r, char* name, char* value) {
    if (r->num_fields >= MAX_NUM_FIELDS) {
        printf("Error: maximum number of fields exceeded.\n");
        return;
    }

    strcpy(r->fields[r->num_fields].name, name);
    strcpy(r->fields[r->num_fields].value, value);

    r->num_fields++;
}

int main() {
    char input[MAX_RESUME_SIZE];
    char* token;
    struct resume resume;

    memset(&resume, 0, sizeof(resume));

    printf("Enter your resume:\n");
    fgets(input, MAX_RESUME_SIZE, stdin);

    token = strtok(input, "\n");
    while (token!= NULL) {
        char* field_name = strtok(token, ":");
        char* field_value = strtok(NULL, ":");

        if (field_name == NULL || field_value == NULL) {
            printf("Error: invalid field format.\n");
            return 1;
        }

        add_field(&resume, field_name, field_value);

        token = strtok(NULL, "\n");
    }

    printf("Resume parsed successfully:\n");
    for (int i = 0; i < resume.num_fields; i++) {
        printf("Field %d: %s = %s\n", i+1, resume.fields[i].name, resume.fields[i].value);
    }

    return 0;
}