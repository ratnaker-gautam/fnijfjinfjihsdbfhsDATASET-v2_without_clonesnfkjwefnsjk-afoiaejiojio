//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_FIELDS 10

typedef struct {
    char name[MAX_SIZE];
    char value[MAX_SIZE];
} field_t;

typedef struct {
    int field_count;
    field_t fields[MAX_FIELDS];
} resume_t;

void add_field(resume_t *resume, char *name, char *value) {
    if (resume->field_count == MAX_FIELDS) {
        printf("Error: Maximum number of fields reached\n");
        exit(1);
    }
    strcpy(resume->fields[resume->field_count].name, name);
    strcpy(resume->fields[resume->field_count].value, value);
    resume->field_count++;
}

void print_resume(resume_t *resume) {
    printf("Name: %s\n", resume->fields[0].value);
    printf("Email: %s\n", resume->fields[1].value);
    printf("Phone: %s\n", resume->fields[2].value);
    printf("Education: %s\n", resume->fields[3].value);
    printf("Experience: %s\n", resume->fields[4].value);
    printf("Skills: %s\n", resume->fields[5].value);
}

int main() {
    resume_t resume;
    memset(&resume, 0, sizeof(resume_t));

    add_field(&resume, "Name", "John Doe");
    add_field(&resume, "Email", "johndoe@example.com");
    add_field(&resume, "Phone", "555-1234");
    add_field(&resume, "Education", "Bachelor's Degree in Computer Science");
    add_field(&resume, "Experience", "5 years of experience in software development");
    add_field(&resume, "Skills", "Proficient in C, Java, and Python");

    print_resume(&resume);

    return 0;
}