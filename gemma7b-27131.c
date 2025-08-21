//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 1000

typedef struct resume_entry {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    struct resume_entry* next;
} resume_entry;

void parse_resume(resume_entry** head) {
    FILE* file = fopen("resume.txt", "r");
    if (file == NULL) {
        return;
    }

    char* line = NULL;
    size_t line_size = 0;

    // Read the resume line by line
    while ((line = fgets(line, line_size, file)) != NULL) {
        // Parse the line and extract the relevant information
        char* name = strchr(line, "Name:");
        char* email = strchr(line, "Email:");
        char* phone = strchr(line, "Phone:");
        char* experience = strchr(line, "Experience:");

        // If the line contains the required information, create a new resume entry
        if (name && email && phone && experience) {
            resume_entry* new_entry = malloc(sizeof(resume_entry));
            strcpy(new_entry->name, name + 5);
            strcpy(new_entry->email, email + 6);
            strcpy(new_entry->phone, phone + 7);
            strcpy(new_entry->experience, experience + 9);

            // Add the new entry to the head of the list
            if (*head == NULL) {
                *head = new_entry;
            } else {
                (*head)->next = new_entry;
            }
        }
    }

    fclose(file);
}

int main() {
    resume_entry* head = NULL;
    parse_resume(&head);

    // Print the list of resume entries
    for (resume_entry* current = head; current; current = current->next) {
        printf("Name: %s\n", current->name);
        printf("Email: %s\n", current->email);
        printf("Phone: %s\n", current->phone);
        printf("Experience: %s\n", current->experience);
        printf("\n");
    }

    return 0;
}