//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

typedef struct Resume
{
    char name[20];
    char email[50];
    char phone[20];
    char address[100];
    struct Resume* next;
} Resume;

int main()
{
    Resume* head = NULL;
    Resume* tail = NULL;
    char* resume_text = "John Doe\n123 Main St\nNew York, NY 10001\n(123) 456-7890\njohn.doe@example.com";

    // Parse resume text and create a linked list of resumes
    char* line = strtok(resume_text, "\n");
    while (line)
    {
        Resume* new_resume = malloc(sizeof(Resume));
        new_resume->next = NULL;

        // Extract name, email, phone, and address
        char* name = strtok(line, ":");
        strcpy(new_resume->name, name);

        char* email = strtok(NULL, ":") ;
        strcpy(new_resume->email, email);

        char* phone = strtok(NULL, ":") ;
        strcpy(new_resume->phone, phone);

        char* address = strtok(NULL, ":") ;
        strcpy(new_resume->address, address);

        // Add new resume to the linked list
        if (head == NULL)
        {
            head = new_resume;
            tail = new_resume;
        }
        else
        {
            tail->next = new_resume;
            tail = new_resume;
        }

        line = strtok(NULL, "\n");
    }

    // Print resumes
    Resume* current = head;
    while (current)
    {
        printf("Name: %s\n", current->name);
        printf("Email: %s\n", current->email);
        printf("Phone: %s\n", current->phone);
        printf("Address: %s\n", current->address);
        printf("\n");
        current = current->next;
    }

    return 0;
}