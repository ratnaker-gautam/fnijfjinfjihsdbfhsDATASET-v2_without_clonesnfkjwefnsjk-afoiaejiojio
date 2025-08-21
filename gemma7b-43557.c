//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume {
    char name[MAX_NAME_LENGTH];
    int age;
    float salary;
    struct Resume* next;
} Resume;

void parseResume(char* resumeText) {
    Resume* head = NULL;
    char* name = NULL;
    int age = 0;
    float salary = 0.0f;

    // Parse name
    name = strtok(resumeText, ":");
    if (name) {
        strcpy(head->name, name);
    }

    // Parse age
    name = strtok(NULL, ":");
    if (name) {
        age = atoi(name);
    }

    // Parse salary
    name = strtok(NULL, ":");
    if (name) {
        salary = atof(name);
    }

    // Create new resume node
    Resume* newNode = malloc(sizeof(Resume));
    newNode->next = head;
    head = newNode;

    // Repeat for remaining resumes
    parseResume(resumeText);
}

int main() {
    char* resumeText = "John Doe: 25: 50000\nJane Doe: 30: 60000";

    parseResume(resumeText);

    return 0;
}