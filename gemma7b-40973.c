//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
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
    char address[MAX_NAME_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    struct Resume* next;
} Resume;

void parse_resume(char* resume_text)
{
    char* name_start = strstr(resume_text, "Name:");
    char* name_end = strstr(name_start, ",");

    char* email_start = strstr(resume_text, "Email:");
    char* email_end = strstr(email_start, ",");

    char* phone_start = strstr(resume_text, "Phone:");
    char* phone_end = strstr(phone_start, ",");

    char* address_start = strstr(resume_text, "Address:");
    char* address_end = strstr(address_start, ",");

    char* experience_start = strstr(resume_text, "Experience:");
    char* experience_end = strstr(experience_start, "References:");

    Resume* new_resume = malloc(sizeof(Resume));
    new_resume->name[0] = '\0';
    strncpy(new_resume->name, name_start + 5, name_end - name_start - 5);

    new_resume->email[0] = '\0';
    strncpy(new_resume->email, email_start + 6, email_end - email_start - 6);

    new_resume->phone[0] = '\0';
    strncpy(new_resume->phone, phone_start + 6, phone_end - phone_start - 6);

    new_resume->address[0] = '\0';
    strncpy(new_resume->address, address_start + 8, address_end - address_start - 8);

    new_resume->experience[0] = '\0';
    strncpy(new_resume->experience, experience_start + 9, experience_end - experience_start - 9);

    new_resume->next = NULL;

    // Add the new resume to the list
    // (code to add resume to list)
}

int main()
{
    char resume_text[] = "Name: John Doe, Email: john.doe@example.com, Phone: (123) 456-7890, Address: 123 Main St, Anytown, CA 95221, Experience: Software Engineer at Google, References: Available upon request.";

    parse_resume(resume_text);

    return 0;
}