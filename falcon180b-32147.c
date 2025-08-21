//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LENGTH 10000
#define MAX_FIELD_LENGTH 100

// Struct to hold a field in the resume
typedef struct {
    char name[MAX_FIELD_LENGTH];
    char value[MAX_FIELD_LENGTH];
} Field;

// Struct to hold the parsed resume
typedef struct {
    int numFields;
    Field fields[MAX_FIELD_LENGTH];
} Resume;

// Function to initialize a field
void initField(Field *field) {
    strcpy(field->name, "");
    strcpy(field->value, "");
}

// Function to initialize a resume
void initResume(Resume *resume) {
    resume->numFields = 0;
}

// Function to add a field to the resume
void addField(Resume *resume, char *name, char *value) {
    Field field;
    initField(&field);
    strcpy(field.name, name);
    strcpy(field.value, value);
    resume->fields[resume->numFields++] = field;
}

// Function to parse a resume
Resume parseResume(char *resumeStr) {
    Resume resume;
    initResume(&resume);
    char *currField = strtok(resumeStr, ",");
    while (currField!= NULL) {
        char *name = strtok(currField, ":");
        char *value = strtok(NULL, ":");
        if (name!= NULL && value!= NULL) {
            addField(&resume, name, value);
        }
        currField = strtok(NULL, ",");
    }
    return resume;
}

// Function to print a resume
void printResume(Resume resume) {
    for (int i = 0; i < resume.numFields; i++) {
        printf("%s: %s\n", resume.fields[i].name, resume.fields[i].value);
    }
}

int main() {
    char resumeStr[MAX_RESUME_LENGTH];
    printf("Enter a resume in the format 'name:value,name:value,...':\n");
    fgets(resumeStr, MAX_RESUME_LENGTH, stdin);
    Resume resume = parseResume(resumeStr);
    printResume(resume);
    return 0;
}