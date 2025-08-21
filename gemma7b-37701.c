//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char summary[MAX_NAME_LENGTH];
} Resume;

int main()
{
    Resume resume;
    char resume_text[] = "John Doe\njohn.doe@example.com\n555-123-4567\nSummary: Highly motivated software engineer with a strong background in Java and C++.";

    // Parse the resume text and fill the resume structure
    parse_resume(resume_text, &resume);

    // Print the parsed resume information
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Summary: %s\n", resume.summary);

    return 0;
}

void parse_resume(char *text, Resume *resume)
{
    // Find the name, email, and phone number
    char *name = strstr(text, "Name:");
    char *email = strstr(text, "Email:");
    char *phone = strstr(text, "Phone:");

    // Extract the values from the text
    if (name)
    {
        name += 6;
        strcpy(resume->name, name);
    }

    if (email)
    {
        email += 8;
        strcpy(resume->email, email);
    }

    if (phone)
    {
        phone += 9;
        strcpy(resume->phone, phone);
    }

    // Find the summary
    char *summary = strstr(text, "Summary:");

    // Extract the summary from the text
    if (summary)
    {
        summary += 9;
        strcpy(resume->summary, summary);
    }
}