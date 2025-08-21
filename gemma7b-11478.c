//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char summary[MAX_NAME_LENGTH];
} Resume;

void parse_resume(Resume *resume, char *resume_text)
{
    char *name_start = strstr(resume_text, "Name:");
    char *name_end = strstr(name_start, "\n");

    strcpy(resume->name, name_start + 5);

    char *email_start = strstr(resume_text, "Email:");
    char *email_end = strstr(email_start, "\n");

    strcpy(resume->email, email_start + 6);

    char *phone_start = strstr(resume_text, "Phone:");
    char *phone_end = strstr(phone_start, "\n");

    strcpy(resume->phone, phone_start + 6);

    char *address_start = strstr(resume_text, "Address:");
    char *address_end = strstr(address_start, "\n");

    strcpy(resume->address, address_start + 8);

    char *summary_start = strstr(resume_text, "Summary:");
    char *summary_end = strstr(summary_start, "\n\n");

    strcpy(resume->summary, summary_start + 8);
}

int main()
{
    Resume resume;
    char resume_text[] = "Name: John Doe\nEmail: john.doe@example.com\nPhone: 555-123-4567\nAddress: 123 Main St., New York, NY 10001\nSummary: Experienced software engineer with a strong background in Java and C++.\n";

    parse_resume(&resume, resume_text);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Summary: %s\n", resume.summary);

    return 0;
}