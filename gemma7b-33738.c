//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct ResumeEntry {
    char name[MAX_NAME_LENGTH];
    int age;
    char occupation[MAX_NAME_LENGTH];
    struct ResumeEntry* next;
} ResumeEntry;

ResumeEntry* parseResume(char* resumeText) {
    ResumeEntry* head = NULL;
    char* name = NULL;
    int age = 0;
    char* occupation = NULL;

    // Parse the resume text line by line
    char* line = strtok(resumeText, "\n");
    while (line) {
        // Find the name, age, and occupation
        if (strstr(line, "Name:") != NULL) {
            name = strtok(line, ":") + 1;
        } else if (strstr(line, "Age:") != NULL) {
            age = atoi(strtok(line, ":") + 1);
        } else if (strstr(line, "Occupation:") != NULL) {
            occupation = strtok(line, ":") + 1;
        }

        // Create a new resume entry
        ResumeEntry* newEntry = malloc(sizeof(ResumeEntry));
        newEntry->name[0] = '\0';
        strcpy(newEntry->name, name);
        newEntry->age = age;
        strcpy(newEntry->occupation, occupation);
        newEntry->next = head;
        head = newEntry;
    }

    return head;
}

int main() {
    char* resumeText = "Name: John Doe\nAge: 25\nOccupation: Software Engineer\n";

    ResumeEntry* head = parseResume(resumeText);

    // Print the resume entries
    ResumeEntry* current = head;
    while (current) {
        printf("Name: %s\n", current->name);
        printf("Age: %d\n", current->age);
        printf("Occupation: %s\n", current->occupation);
        printf("\n");
        current = current->next;
    }

    return 0;
}