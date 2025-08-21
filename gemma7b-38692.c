//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 1000

typedef struct resume_entry {
    char name[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    struct resume_entry* next;
} resume_entry;

void parse_resume(char* resume_text) {
    resume_entry* head = NULL;
    resume_entry* current = NULL;

    // Extract the name and experience sections
    char* name_section = strstr(resume_text, "Name:");
    char* experience_section = strstr(resume_text, "Experience:");

    // Create a new resume entry
    current = (resume_entry*)malloc(sizeof(resume_entry));
    current->next = NULL;

    // Parse the name section
    name_section += 5; // Skip the "Name:" label
    strncpy(current->name, name_section, MAX_NAME_LENGTH - 1);

    // Parse the experience section
    experience_section += 9; // Skip the "Experience:" label
    strncpy(current->experience, experience_section, MAX_EXPERIENCE_LENGTH - 1);

    // Add the entry to the linked list
    if (head == NULL) {
        head = current;
    } else {
        current->next = head;
        head = current;
    }

    // Repeat the process for the remaining entries
    while (strstr(resume_text, "Name:") != NULL) {
        current = (resume_entry*)malloc(sizeof(resume_entry));
        current->next = NULL;

        name_section = strstr(resume_text, "Name:");
        name_section += 5;
        strncpy(current->name, name_section, MAX_NAME_LENGTH - 1);

        experience_section = strstr(resume_text, "Experience:");
        experience_section += 9;
        strncpy(current->experience, experience_section, MAX_EXPERIENCE_LENGTH - 1);

        current->next = head;
        head = current;
    }

    // Print the parsed entries
    resume_entry* temp = head;
    while (temp) {
        printf("Name: %s\n", temp->name);
        printf("Experience: %s\n", temp->experience);
        printf("\n");
        temp = temp->next;
    }
}

int main() {
    char* resume_text = "Name: John Doe\nExperience: Software Engineer at Google\n\nName: Jane Doe\nExperience: Marketing Manager at Apple\n";

    parse_resume(resume_text);

    return 0;
}