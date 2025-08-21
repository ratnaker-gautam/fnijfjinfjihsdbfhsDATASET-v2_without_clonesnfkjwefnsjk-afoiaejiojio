//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

typedef struct ResumeEntry
{
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    struct ResumeEntry* next;
} ResumeEntry;

void parseResume(char* resumeText)
{
    ResumeEntry* head = NULL;
    char* line = strtok(resumeText, "\n");

    while (line)
    {
        char* name = strtok(line, ":");
        char* value = strtok(NULL, ":") + 1;

        if (strcmp(name, "Name") == 0)
        {
            strcpy(head->name, value);
        }
        else if (strcmp(name, "Email") == 0)
        {
            strcpy(head->email, value);
        }
        else if (strcmp(name, "Phone") == 0)
        {
            strcpy(head->phone, value);
        }
        else if (strcmp(name, "Address") == 0)
        {
            strcpy(head->address, value);
        }

        head = malloc(sizeof(ResumeEntry));
        head->next = NULL;
        line = strtok(NULL, "\n");
    }

    // Print the parsed resume entries
    ResumeEntry* current = head;
    while (current)
    {
        printf("Name: %s\n", current->name);
        printf("Email: %s\n", current->email);
        printf("Phone: %s\n", current->phone);
        printf("Address: %s\n", current->address);
        printf("\n");
        current = current->next;
    }
}

int main()
{
    char* resumeText = "Name: John Doe\nEmail: john.doe@example.com\nPhone: 123-456-7890\nAddress: 123 Main St., New York, NY 10001";

    parseResume(resumeText);

    return 0;
}