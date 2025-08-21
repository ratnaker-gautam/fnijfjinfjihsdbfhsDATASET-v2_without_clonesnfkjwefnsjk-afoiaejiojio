//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
    char summary[200];
    char skills[100];
} Resume;

int main() {
    Resume resume;
    char *resume_text = "John Doe\njohn.doe@gmail.com\n(123) 456-7890\n123 Main St., New York, NY 10001\nSummary: Experienced software engineer with a strong background in software development and a passion for learning new technologies. Skills: Java, Python, C++, JavaScript, SQL, NoSQL.";

    parse_resume(resume_text, &resume);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Summary: %s\n", resume.summary);
    printf("Skills: %s\n", resume.skills);

    return 0;
}

void parse_resume(char *text, Resume *resume) {
    char *name = strstr(text, "Name:");
    char *email = strstr(text, "Email:");
    char *phone = strstr(text, "Phone:");
    char *address = strstr(text, "Address:");
    char *summary = strstr(text, "Summary:");
    char *skills = strstr(text, "Skills:");

    if (name) {
        name = name + 5;
        strcpy(resume->name, name);
    }

    if (email) {
        email = email + 6;
        strcpy(resume->email, email);
    }

    if (phone) {
        phone = phone + 6;
        strcpy(resume->phone, phone);
    }

    if (address) {
        address = address + 8;
        strcpy(resume->address, address);
    }

    if (summary) {
        summary = summary + 8;
        strcpy(resume->summary, summary);
    }

    if (skills) {
        skills = skills + 6;
        strcpy(resume->skills, skills);
    }
}