//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume {
    char name[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char summary[MAX_NAME_LENGTH];
} Resume;

int main() {
    Resume resume;
    char resume_text[1000];

    // Get the resume text from the user
    printf("Enter the resume text: ");
    fgets(resume_text, 1000, stdin);

    // Parse the resume text and fill the resume structure
    parse_resume(resume_text, &resume);

    // Print the resume information
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Summary: %s\n", resume.summary);

    return 0;
}

void parse_resume(char *resume_text, Resume *resume) {
    char *name_start, *name_end, *address_start, *address_end, *phone_start, *phone_end, *email_start, *email_end, *summary_start, *summary_end;

    // Find the start and end of the name, address, phone, email, and summary sections
    name_start = strstr(resume_text, "Name:");
    name_end = strstr(name_start, "\n");

    address_start = strstr(name_end, "Address:");
    address_end = strstr(address_start, "\n");

    phone_start = strstr(address_end, "Phone:");
    phone_end = strstr(phone_start, "\n");

    email_start = strstr(phone_end, "Email:");
    email_end = strstr(email_start, "\n");

    summary_start = strstr(email_end, "Summary:");
    summary_end = strstr(summary_start, "\n");

    // Copy the data from the sections to the resume structure
    strncpy(resume->name, name_start, name_end - name_start);
    strncpy(resume->address, address_start, address_end - address_start);
    strncpy(resume->phone, phone_start, phone_end - phone_start);
    strncpy(resume->email, email_start, email_end - email_start);
    strncpy(resume->summary, summary_start, summary_end - summary_start);
}