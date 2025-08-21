//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[200];
} Resume;

// Function prototypes
void parseResume(const char *filename, Resume *resumes, int *count);
void printResumes(const Resume *resumes, int count);
void processLine(char *line, Resume *resume, int index);
void surpriseMe();

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;
    
    printf("🎉 Welcome to the Resume Parsing System! 🎉\n");
    
    parseResume("resumes.txt", resumes, &resumeCount);
    
    printf("\n📝 Parsed Resumes:\n");
    printResumes(resumes, resumeCount);
    
    surpriseMe();

    return 0;
}

void parseResume(const char *filename, Resume *resumes, int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "⚠️  Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    Resume currentResume;
    int index = -1;

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            index++;
            memcpy(currentResume.name, line + 5, strlen(line) - 6); // remove "Name:" and newline
            currentResume.name[strcspn(currentResume.name, "\n")] = 0; // Remove new line character
        } else if (strncmp(line, "Email:", 6) == 0) {
            memcpy(currentResume.email, line + 6, strlen(line) - 7); // remove "Email:" and newline
            currentResume.email[strcspn(currentResume.email, "\n")] = 0; 
        } else if (strncmp(line, "Phone:", 6) == 0) {
            memcpy(currentResume.phone, line + 6, strlen(line) - 7); // remove "Phone:" and newline
            currentResume.phone[strcspn(currentResume.phone, "\n")] = 0; 
        } else if (strncmp(line, "Skills:", 7) == 0) {
            memcpy(currentResume.skills, line + 7, strlen(line) - 8); // remove "Skills:" and newline
            currentResume.skills[strcspn(currentResume.skills, "\n")] = 0;
            resumes[index] = currentResume; // store the current resume
            (*count)++;
        }
    }
    
    fclose(file);
}

void printResumes(const Resume *resumes, int count) {
    for (int i = 0; i < count; i++) {
        printf("👤 Resume %d:\n", i + 1);
        printf("   Name: %s\n", resumes[i].name);
        printf("   Email: %s\n", resumes[i].email);
        printf("   Phone: %s\n", resumes[i].phone);
        printf("   Skills: %s\n", resumes[i].skills);
        printf("\n");
    }
}

void surpriseMe() {
    printf("🎈 Surprise Element! Here's a random fact about resumes:\n");
    printf("Did you know? A well-crafted resume can increase your chances of getting hired by 30%!\n");
    printf("🌟 Make sure to tailor your resume for each application you send out to stand out!\n");
}