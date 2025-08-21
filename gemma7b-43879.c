//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} Resume;

void parse_resume(char *resume_text)
{
    Resume resume;

    // Extract the name from the resume text
    char *name_start = strstr(resume_text, "Name:");
    if (name_start)
    {
        name_start += 5; // Skip "Name:" and whitespace
        strcpy(resume.name, name_start);
    }

    // Extract the address from the resume text
    char *address_start = strstr(resume_text, "Address:");
    if (address_start)
    {
        address_start += 8; // Skip "Address:" and whitespace
        strcpy(resume.address, address_start);
    }

    // Extract the phone number from the resume text
    char *phone_start = strstr(resume_text, "Phone:");
    if (phone_start)
    {
        phone_start += 6; // Skip "Phone:" and whitespace
        strcpy(resume.phone, phone_start);
    }

    // Extract the email address from the resume text
    char *email_start = strstr(resume_text, "Email:");
    if (email_start)
    {
        email_start += 7; // Skip "Email:" and whitespace
        strcpy(resume.email, email_start);
    }

    // Print the extracted information
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
}

int main()
{
    char resume_text[] = "Name: John Doe\nAddress: 123 Main St.\nPhone: (555) 123-4567\nEmail: john.doe@example.com";

    parse_resume(resume_text);

    return 0;
}