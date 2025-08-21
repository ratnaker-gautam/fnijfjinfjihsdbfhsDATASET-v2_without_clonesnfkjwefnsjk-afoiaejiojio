//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255
#define MAX_EXPERIENCE_LENGTH 500

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    struct Resume* next;
} Resume;

void parse_resume(char* resume_text)
{
    Resume* head = NULL;
    Resume* current = NULL;

    char* name_start = strstr(resume_text, "Name:");
    char* name_end = strstr(name_start, ",");
    char name[MAX_NAME_LENGTH];
    strncpy(name, name_start + 5, name_end - name_start - 5);

    char* email_start = strstr(resume_text, "Email:");
    char* email_end = strstr(email_start, "@");
    char email[MAX_NAME_LENGTH];
    strncpy(email, email_start + 6, email_end - email_start - 6);

    char* phone_start = strstr(resume_text, "Phone:");
    char* phone_end = strstr(phone_start, "}");
    char phone[MAX_NAME_LENGTH];
    strncpy(phone, phone_start + 6, phone_end - phone_start - 6);

    char* experience_start = strstr(resume_text, "Experience:");
    char* experience_end = strstr(experience_start, "References:");
    char experience[MAX_EXPERIENCE_LENGTH];
    strncpy(experience, experience_start + 8, experience_end - experience_start - 8);

    if (head == NULL)
    {
        head = current = malloc(sizeof(Resume));
        memset(head, 0, sizeof(Resume));
    }
    else
    {
        current = malloc(sizeof(Resume));
        memset(current, 0, sizeof(Resume));
        current->next = head;
        head = current;
    }

    strcpy(head->name, name);
    strcpy(head->email, email);
    strcpy(head->phone, phone);
    strcpy(head->experience, experience);

    head->next = NULL;
}

int main()
{
    char resume_text[] = "Name: John Doe, Email: john.doe@example.com, Phone: (123) 456-7890, Experience: Software Engineer at ACME Inc. for 5 years, References: Available upon request.";

    parse_resume(resume_text);

    return 0;
}