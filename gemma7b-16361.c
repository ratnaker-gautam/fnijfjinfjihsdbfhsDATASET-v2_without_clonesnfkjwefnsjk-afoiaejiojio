//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Resume {
    char name[256];
    char address[256];
    char phone[256];
    char email[256];
    char summary[256];
} Resume;

void parseResume(char *resumeText) {
    Resume resume;
    char *p = resumeText;
    char *nameStart = strstr(p, "Name:");
    char *nameEnd = strstr(nameStart, "\n");
    strcpy(resume.name, nameStart + 5);

    char *addressStart = strstr(nameEnd, "Address:");
    char *addressEnd = strstr(addressStart, "\n");
    strcpy(resume.address, addressStart + 8);

    char *phoneStart = strstr(addressEnd, "Phone:");
    char *phoneEnd = strstr(phoneStart, "\n");
    strcpy(resume.phone, phoneStart + 6);

    char *emailStart = strstr(phoneEnd, "Email:");
    char *emailEnd = strstr(emailStart, "\n");
    strcpy(resume.email, emailStart + 6);

    char *summaryStart = strstr(emailEnd, "Summary:");
    char *summaryEnd = strstr(summaryStart, "\n");
    strcpy(resume.summary, summaryStart + 8);

    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Summary: %s\n", resume.summary);
}

int main() {
    char *resumeText = "Name: John Doe\n"
                          "Address: 123 Main St, New York, NY 10001\n"
                          "Phone: (123) 456-7890\n"
                          "Email: john.doe@example.com\n"
                          "Summary: Experienced software engineer with 5+ years of experience in the tech industry.\n";

    parseResume(resumeText);

    return 0;
}