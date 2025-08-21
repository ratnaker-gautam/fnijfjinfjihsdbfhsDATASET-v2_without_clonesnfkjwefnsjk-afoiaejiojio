//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 500

typedef struct resume_entry {
    char name[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    struct resume_entry* next;
} resume_entry;

resume_entry* parse_resume(char* resume_text) {
    resume_entry* head = NULL;
    char* name_start = NULL;
    char* experience_start = NULL;
    char* current_line = NULL;

    // Allocate memory for the first resume entry
    head = malloc(sizeof(resume_entry));
    if (head == NULL) {
        return NULL;
    }

    // Extract the name and experience sections from the resume text
    name_start = strstr(resume_text, "Name:");
    experience_start = strstr(name_start, "Experience:");

    // Parse each line of the experience section
    current_line = experience_start;
    while (current_line) {
        // Allocate memory for a new resume entry
        resume_entry* new_entry = malloc(sizeof(resume_entry));
        if (new_entry == NULL) {
            return NULL;
        }

        // Copy the name and experience from the current line
        strncpy(new_entry->name, name_start, MAX_NAME_LENGTH - 1);
        strncpy(new_entry->experience, current_line, MAX_EXPERIENCE_LENGTH - 1);

        // Link the new entry to the head
        new_entry->next = head;
        head = new_entry;

        // Move to the next line of the experience section
        current_line = strstr(current_line, "\n");
    }

    return head;
}

int main() {
    char* resume_text = "Name: John Doe\n"
                           "Experience:\n"
                           "Software Engineer, Google Inc.\n"
                           "New York, NY\n"
                           "2010-2015\n"
                           "Designed and implemented software for a variety of clients.\n"
                           "Senior Software Engineer, Microsoft Corp.\n"
                           "Seattle, WA\n"
                           "2005-2010\n"
                           "Led a team of engineers in developing new software.\n";

    resume_entry* head = parse_resume(resume_text);

    // Print the name and experience of each resume entry
    for (resume_entry* current = head; current; current = current->next) {
        printf("Name: %s\n", current->name);
        printf("Experience: %s\n", current->experience);
        printf("\n");
    }

    return 0;
}