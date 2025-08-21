//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100 // Maximum number of resumes
#define MAX_LINE_LENGTH 1024 // Max length of a line in a resume
#define MAX_SKILLS 10 // Max number of skills

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[MAX_SKILLS][50];
    int skill_count;
} Resume;

Resume resumes[MAX_RESUMES];
int resume_count = 0;

// Function prototypes
void parseResume(const char *filepath);
void extractSkills(char *line, Resume *resume);
void displayResumes();

int main() {
    printf("Welcome to the Shockingly Awesome Resume Parser!\n");
    
    // File paths for testing
    const char *filenames[] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt"
    };

    for (int i = 0; i < 3; i++) {
        printf("Parsing %s...\n", filenames[i]);
        parseResume(filenames[i]);
    }

    displayResumes();
    
    return 0;
}

void parseResume(const char *filepath) {
    FILE *file = fopen(filepath, "r");
    if (!file) {
        printf("Error! Can't open file: %s\n", filepath);
        return;
    }
    
    Resume resume;
    resume.skill_count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Strip newline character
        line[strcspn(line, "\n")] = 0;
        
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", resume.name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", resume.email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", resume.phone);
        } else if (strstr(line, "Skills:")) {
            extractSkills(line, &resume);
        }
    }

    fclose(file);

    if (resume_count < MAX_RESUMES) {
        resumes[resume_count++] = resume;
        printf("Parsed resume: %s\n", resume.name);
    } else {
        printf("Max resumes reached! Cannot add more.\n");
    }
}

void extractSkills(char *line, Resume *resume) {
    char *token = strtok(line + strlen("Skills: "), ",");
    while (token != NULL && resume->skill_count < MAX_SKILLS) {
        strcpy(resume->skills[resume->skill_count++], token);
        token = strtok(NULL, ",");
    }
}

void displayResumes() {
    printf("\n==================== Parsed Resumes ====================\n");
    for (int i = 0; i < resume_count; i++) {
        printf("Resume #%d\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Phone: %s\n", resumes[i].phone);
        printf("Skills: ");
        for (int j = 0; j < resumes[i].skill_count; j++) {
            printf("%s%s", resumes[i].skills[j], (j < resumes[i].skill_count - 1) ? ", " : "");
        }
        printf("\n\n");
    }
    printf("=========================================================\n");
}