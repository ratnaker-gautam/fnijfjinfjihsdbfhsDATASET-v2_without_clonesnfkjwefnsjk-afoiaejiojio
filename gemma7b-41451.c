//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>

typedef struct Resume {
    char name[20];
    char address[50];
    char phone[20];
    char email[50];
} Resume;

void parse_resume(char *resume_text) {
    Resume resume;

    // Extract the name
    char *name_start = strstr(resume_text, "Name:");
    if (name_start) {
        name_start += 5;
        strcpy(resume.name, name_start);
    }

    // Extract the address
    char *address_start = strstr(resume_text, "Address:");
    if (address_start) {
        address_start += 8;
        strcpy(resume.address, address_start);
    }

    // Extract the phone number
    char *phone_start = strstr(resume_text, "Phone:");
    if (phone_start) {
        phone_start += 6;
        strcpy(resume.phone, phone_start);
    }

    // Extract the email address
    char *email_start = strstr(resume_text, "Email:");
    if (email_start) {
        email_start += 7;
        strcpy(resume.email, email_start);
    }

    // Print the resume information
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
}

int main() {
    char resume_text[] = "Name: John Doe\nAddress: 123 Main St.\nPhone: (555) 123-4567\nEmail: john.doe@example.com";

    parse_resume(resume_text);

    return 0;
}