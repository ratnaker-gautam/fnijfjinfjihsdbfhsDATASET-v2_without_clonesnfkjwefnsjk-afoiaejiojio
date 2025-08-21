//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

void add_field(resume_t *r, char *name, char *value) {
    int i;
    for(i=0; i<r->num_fields; i++) {
        if(strcmp(r->fields[i].name, name) == 0) {
            free(r->fields[i].value);
            r->fields[i].value = strdup(value);
            return;
        }
    }
    if(r->num_fields >= MAX_NUM_FIELDS) {
        printf("Error: maximum number of fields exceeded\n");
        exit(1);
    }
    r->fields[r->num_fields].name = strdup(name);
    r->fields[r->num_fields].value = strdup(value);
    r->num_fields++;
}

void print_resume(resume_t *r) {
    int i;
    for(i=0; i<r->num_fields; i++) {
        printf("%s: %s\n", r->fields[i].name, r->fields[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    resume_t r = {0};
    while(fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if(strlen(line) == 0) {
            if(r.num_fields > 0) {
                print_resume(&r);
                memset(&r, 0, sizeof(resume_t));
            }
        } else {
            char *name = strtok(line, ":");
            char *value = strtok(NULL, ":");
            if(name == NULL || value == NULL) {
                printf("Error: invalid input\n");
                exit(1);
            }
            add_field(&r, name, value);
        }
    }
    if(r.num_fields > 0) {
        print_resume(&r);
    }
    return 0;
}