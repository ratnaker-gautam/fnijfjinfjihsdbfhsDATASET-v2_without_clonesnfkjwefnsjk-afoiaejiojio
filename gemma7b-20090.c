//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // 1. Define the resume data structure
    typedef struct Resume {
        char name[100];
        char email[100];
        char phone[20];
        char address[200];
        char summary[500];
    } Resume;

    // 2. Create a resume parsing function
    int parseResume(Resume *resume, char *resumeText) {
        // 2.1 Extract the candidate's name
        char *nameStart = strstr(resumeText, "Name:");
        if (nameStart) {
            nameStart += 5;
            strcpy(resume->name, nameStart);
        }

        // 2.2 Extract the candidate's email address
        char *emailStart = strstr(resumeText, "Email:");
        if (emailStart) {
            emailStart += 6;
            strcpy(resume->email, emailStart);
        }

        // 2.3 Extract the candidate's phone number
        char *phoneStart = strstr(resumeText, "Phone:");
        if (phoneStart) {
            phoneStart += 5;
            strcpy(resume->phone, phoneStart);
        }

        // 2.4 Extract the candidate's address
        char *addressStart = strstr(resumeText, "Address:");
        if (addressStart) {
            addressStart += 7;
            strcpy(resume->address, addressStart);
        }

        // 2.5 Extract the candidate's summary
        char *summaryStart = strstr(resumeText, "Summary:");
        if (summaryStart) {
            summaryStart += 7;
            strcpy(resume->summary, summaryStart);
        }

        return 0;
    }

    // 3. Read the resume text from a file
    FILE *file = fopen("resume.txt", "r");
    char *resumeText = NULL;
    size_t textSize = 0;

    if (file) {
        fseek(file, 0L, SEEK_END);
        textSize = ftell(file);
        resumeText = malloc(textSize);
        rewind(file);
        fread(resumeText, textSize, 1, file);
        fclose(file);
    }

    // 4. Create a resume object
    Resume resume;

    // 5. Parse the resume
    parseResume(&resume, resumeText);

    // 6. Print the parsed resume data
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Summary: %s\n", resume.summary);

    return 0;
}