//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume {
    char name[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char summary[MAX_NAME_LENGTH];
} Resume;

int main() {
    Resume resume;
    char resume_text[] = "John Doe\njohn.doe@gmail.com\n(123) 456-7890\n123 Main St., New York, NY 10001\nSummary: Experienced software engineer with 5+ years of experience in developing and maintaining web applications.\n";

    // Parse the resume text and fill the resume structure
    parse_resume(resume_text, &resume);

    // Print the parsed resume information
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Summary: %s\n", resume.summary);

    return 0;
}

void parse_resume(char *resume_text, Resume *resume) {
    // Extract the name, email, phone, and address
    char *name = strchr(resume_text, "Name:") + 5;
    char *email = strchr(resume_text, "Email:") + 6;
    char *phone = strchr(resume_text, "Phone:") + 6;
    char *address = strchr(resume_text, "Address:") + 7;

    // Copy the extracted information into the resume structure
    strcpy(resume->name, name);
    strcpy(resume->email, email);
    strcpy(resume->phone, phone);
    strcpy(resume->address, address);

    // Extract the summary
    char *summary = strchr(resume_text, "Summary:") + 8;

    // Copy the summary into the resume structure
    strcpy(resume->summary, summary);
}