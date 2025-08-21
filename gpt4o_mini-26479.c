//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUME_LENGTH 1024

// Struct to hold the resume information
typedef struct Resume {
    char name[50];
    char email[50];
    char phone[20];
    char skills[200];
} Resume;

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to parse the resume (Weird Resume Parser!)
void parseResume(const char *resumeText, Resume *resumeData) {
    char *line = strtok((char *)resumeText, "\n");
    while(line != NULL) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %49[^\n]", resumeData->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %49[^\n]", resumeData->email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %19[^\n]", resumeData->phone);
        } else if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "Skills: %199[^\n]", resumeData->skills);
        }
        line = strtok(NULL, "\n");
    }
}

// Function to display the parsed resume (In an Epic Way!)
void displayResume(const Resume *resumeData) {
    printf("👤 Name: %s\n", resumeData->name);
    printf("📧 Email: %s\n", resumeData->email);
    printf("📞 Phone: %s\n", resumeData->phone);
    printf("💻 Skills: %s\n", resumeData->skills);
    printf("\n===========================\n");
    printf("✨ Your resume has been parsed successfully! ✨\n");
    printf("Let’s get you hired! 🤖\n");
}

int main() {
    // Sample resume text (For your Quirky Characters)
    char sampleResume[MAX_RESUME_LENGTH] = "Name: John Doe\n"
                                            "Email: johndoe@example.com\n"
                                            "Phone: +1234567890\n"
                                            "Skills: C, C++, Hacking, Funny programming jokes\n";

    Resume myResume;
    memset(&myResume, 0, sizeof(Resume)); // Initializing the Resume to null

    // Let's parse this beautiful piece of digital art!
    printf("🎉 Parsing Your Resume... One Line at a Time! 🎉\n");
    parseResume(sampleResume, &myResume);

    // Deploying an Epic Presentation of the Resume
    displayResume(&myResume);

    // Making sure the resume data is spelled correctly
    toLowerCase(myResume.email);
    printf("📧 Lowercased Email for Internet Safety: %s\n", myResume.email);

    // And what do we say to the person who made this resume possible?
    printf("🤖 Thanks for trusting us to ‘parse’ your life!\n");
    printf("Remember: Life is short, and so are bad resumes!\n");

    return 0;
}