//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUME_COUNT 100
#define MAX_SKILL_COUNT 20

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char education[100];
    char skills[MAX_SKILL_COUNT][30];
    int skill_count;
} Resume;

void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("🔥 Oops! Could not open file: %s\n", filename);
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    resume->skill_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume->name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume->email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume->phone);
        } else if (strstr(line, "Education:")) {
            sscanf(line, "Education: %[^\n]", resume->education);
        } else if (strstr(line, "Skills:")) {
            char *token = strtok(line + 8, ", "); // Skip "Skills: "
            while (token != NULL && resume->skill_count < MAX_SKILL_COUNT) {
                strcpy(resume->skills[resume->skill_count], token);
                resume->skill_count++;
                token = strtok(NULL, ", ");
            }
        }
    }

    fclose(file);
    printf("🎉 Successfully parsed the resume from %s!\n", filename);
}

void printResume(const Resume *resume) {
    printf("\n========== PARSED RESUME ==========\n");
    printf("📛 Name: %s\n", resume->name);
    printf("📧 Email: %s\n", resume->email);
    printf("📞 Phone: %s\n", resume->phone);
    printf("🎓 Education: %s\n", resume->education);
    printf("💼 Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\n===================================\n");
}

int main() {
    printf("🚀 Welcome to the Resume Parsing System!\n");

    Resume resumes[MAX_RESUME_COUNT];
    int resume_count = 0;

    // Example resumes to parse
    const char *resumeFiles[] = {
        "resume1.txt", 
        "resume2.txt", 
        "resume3.txt"
    };
    int num_files = sizeof(resumeFiles) / sizeof(resumeFiles[0]);

    for (int i = 0; i < num_files; i++) {
        printf("📄 Parsing resume file: %s\n", resumeFiles[i]);
        parseResume(resumeFiles[i], &resumes[resume_count]);
        resume_count++;
    }
    
    // Print all parsed resumes
    for (int i = 0; i < resume_count; i++) {
        printResume(&resumes[i]);
    }

    return 0;
}