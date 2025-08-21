//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume
{
    char name[MAX_NAME_LENGTH];
    int age;
    char occupation[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
} Resume;

void parse_resume(char *resume_text)
{
    char *name_start = strstr(resume_text, "Name:");
    char *name_end = strstr(name_start, "Age:");

    char *age_start = name_end + 1;
    int age = atoi(age_start);

    char *occupation_start = strstr(name_end, "Occupation:");
    char *occupation_end = strstr(occupation_start, "Address:");

    char *address_start = occupation_end + 1;
    char *address_end = strstr(address_start, "Email:");

    char *email_start = address_end + 1;
    char *email_end = strstr(email_start, "Phone:");

    char *phone_start = email_end + 1;
    char *phone_end = strstr(phone_start, "END");

    Resume resume;
    strcpy(resume.name, name_start + 1);
    resume.age = age;
    strcpy(resume.occupation, occupation_start + 1);
    strcpy(resume.address, address_start + 1);
    strcpy(resume.email, email_start + 1);
    strcpy(resume.phone, phone_start + 1);

    // Print the parsed resume information
    printf("Name: %s\n", resume.name);
    printf("Age: %d\n", resume.age);
    printf("Occupation: %s\n", resume.occupation);
    printf("Address: %s\n", resume.address);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
}

int main()
{
    char resume_text[] = "Name: John Doe\nAge: 25\nOccupation: Software Engineer\nAddress: 123 Main St.\nEmail: john.doe@example.com\nPhone: (123) 456-7890\nEND";

    parse_resume(resume_text);

    return 0;
}