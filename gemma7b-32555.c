//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

typedef struct Resume {
    char name[MAX_NAME_LENGTH];
    int age;
    char occupation[MAX_NAME_LENGTH];
    char address[MAX_NAME_LENGTH];
    char phone[MAX_NAME_LENGTH];
    char email[MAX_NAME_LENGTH];
} Resume;

void parse_resume(Resume *resume, char *resume_text) {
    char *name_start, *name_end, *occupation_start, *occupation_end, *address_start, *address_end, *phone_start, *phone_end, *email_start, *email_end;

    name_start = strstr(resume_text, "Name:");
    name_end = strstr(name_start, "\n");

    occupation_start = strstr(name_end, "Occupation:");
    occupation_end = strstr(occupation_start, "\n");

    address_start = strstr(occupation_end, "Address:");
    address_end = strstr(address_start, "\n");

    phone_start = strstr(address_end, "Phone:");
    phone_end = strstr(phone_start, "\n");

    email_start = strstr(phone_end, "Email:");
    email_end = strstr(email_start, "\n");

    strcpy(resume->name, name_start + 5);
    resume->age = atoi(strtok(phone_start, "-"));
    strcpy(resume->occupation, occupation_start + 9);
    strcpy(resume->address, address_start + 8);
    strcpy(resume->phone, phone_start + 6);
    strcpy(resume->email, email_start + 6);
}

int main() {
    Resume resume;
    char resume_text[] = "Name: John Doe\n"
                              "Age: 25\n"
                              "Occupation: Software Engineer\n"
                              "Address: 123 Main St.\n"
                              "Phone: (555) 123-4567\n"
                              "Email: john.doe@example.com\n";

    parse_resume(&resume, resume_text);

    printf("Name: %s\n", resume.name);
    printf("Age: %d\n", resume.age);
    printf("Occupation: %s\n", resume.occupation);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);

    return 0;
}