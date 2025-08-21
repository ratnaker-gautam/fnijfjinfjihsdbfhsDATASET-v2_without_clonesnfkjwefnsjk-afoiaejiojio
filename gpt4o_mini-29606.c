//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256
#define MAX_RESUMES 10

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char skills[MAX_LENGTH];
} Resume;

void displayResume(const Resume *r) {
    printf("\n🎉🎉 Let's look at the amazing resume of: %s! 🎉🎉\n", r->name);
    printf("📧 Email  : %s\n", r->email);
    printf("📞 Phone  : %s\n", r->phone);
    printf("🛠️ Skills : %s\n", r->skills);
    printf("===============================================\n");
}

void parseResume(const char *filename, Resume *r) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("🤦‍♂️ Oops! Couldn't open the resume file: %s\n", filename);
        return;
    }

    fgets(r->name, MAX_LENGTH, file);
    r->name[strcspn(r->name, "\n")] = 0;  // Remove newline character

    fgets(r->email, MAX_LENGTH, file);
    r->email[strcspn(r->email, "\n")] = 0;

    fgets(r->phone, MAX_LENGTH, file);
    r->phone[strcspn(r->phone, "\n")] = 0;

    fgets(r->skills, MAX_LENGTH, file);
    r->skills[strcspn(r->skills, "\n")] = 0;

    fclose(file);
}

void loadResumes(const char *filenames[], Resume resumes[], int count) {
    for (int i = 0; i < count; i++) {
        parseResume(filenames[i], &resumes[i]);
    }
}

int main() {
    const char *resumeFiles[MAX_RESUMES] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt",
        // Add more resume files as needed
    };

    Resume resumes[MAX_RESUMES];

    printf("🌟 Welcome to the Resume Parser! 🌟\n");
    printf("We will load a maximum of %d resumes. Let's get started! 🎊\n", MAX_RESUMES);
    
    loadResumes(resumeFiles, resumes, MAX_RESUMES);

    printf("\n✨ Here's what we've found in the resumes! ✨\n");
    for (int i = 0; i < MAX_RESUMES; i++) {
        if (strlen(resumes[i].name) > 0) {
            displayResume(&resumes[i]);
        }
    }

    printf("🎈🎈 Thank you for using the Resume Parser! Enjoy your day! 🎈🎈\n");

    return 0;
}