//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct ResumeEntry {
    char name[MAX_NAME_LENGTH];
    int age;
    char occupation[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    struct ResumeEntry* next;
} ResumeEntry;

int main() {
    ResumeEntry* head = NULL;
    char resumeText[] = "John Doe, 25, Software Engineer, john.doe@example.com\nJane Doe, 30, Nurse, jane.doe@example.com\n";

    // Parse the resume text and create a linked list of resume entries
    char* line = strtok(resumeText, "\n");
    while (line) {
        ResumeEntry* newEntry = (ResumeEntry*)malloc(sizeof(ResumeEntry));
        newEntry->next = head;
        head = newEntry;

        // Extract the name, age, occupation, and email from the line
        char* name = strtok(line, ",");
        strcpy(newEntry->name, name);

        int age = atoi(strtok(NULL, ","));
        newEntry->age = age;

        char* occupation = strtok(NULL, ",");
        strcpy(newEntry->occupation, occupation);

        char* email = strtok(NULL, "\n");
        strcpy(newEntry->email, email);
    }

    // Print the list of resume entries
    ResumeEntry* current = head;
    while (current) {
        printf("Name: %s\n", current->name);
        printf("Age: %d\n", current->age);
        printf("Occupation: %s\n", current->occupation);
        printf("Email: %s\n", current->email);
        printf("\n");
        current = current->next;
    }

    return 0;
}