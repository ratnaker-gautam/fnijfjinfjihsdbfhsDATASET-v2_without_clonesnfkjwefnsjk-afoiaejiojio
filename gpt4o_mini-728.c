//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char skills[500];
    char experience[500];
    char education[500];
} Resume;

void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Skills:")) {
            sscanf(line, "Skills: %[^\n]", resume->skills);
        } else if (strstr(line, "Experience:")) {
            sscanf(line, "Experience: %[^\n]", resume->experience);
        } else if (strstr(line, "Education:")) {
            sscanf(line, "Education: %[^\n]", resume->education);
        }
    }

    fclose(file);
}

void displayResume(const Resume *resume) {
    printf("====== Parsed Resume ======\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("Education: %s\n", resume->education);
    printf("==========================\n");
}

void futuristicParsingSystem() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    // Example files (in reality, these would be input files)
    const char *resumeFiles[] = {
        "resume1.txt",
        "resume2.txt",
        // Add paths to more resume files as needed
    };

    for (int i = 0; i < sizeof(resumeFiles)/sizeof(resumeFiles[0]); i++) {
        parseResume(resumeFiles[i], &resumes[resumeCount]);
        resumeCount++;
    }

    for (int i = 0; i < resumeCount; i++) {
        displayResume(&resumes[i]);
    }
}

int main() {
    futuristicParsingSystem();
    return 0;
}