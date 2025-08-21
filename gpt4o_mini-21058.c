//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 100
#define MAX_EXPERIENCE 10
#define MAX_EDUCATION 5

typedef struct {
    char name[MAX_LENGTH];
    char email[MAX_LENGTH];
    char phone[MAX_LENGTH];
    char experience[MAX_EXPERIENCE][MAX_LENGTH];
    char education[MAX_EDUCATION][MAX_LENGTH];
    char skills[MAX_LENGTH];
    int exp_count;
    int edu_count;
} Resume;

// Function prototypes
void parseResume(const char *filename);
void displayResume(Resume resume);

int main() {
    const char *filename = "resumes.txt";
    parseResume(filename);
    return 0;
}

void parseResume(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;
    char line[MAX_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%[^\n]", resumes[resume_count].name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resumes[resume_count].email);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", resumes[resume_count].phone);
        } else if (strncmp(line, "Experience:", 11) == 0) {
            resumes[resume_count].exp_count = 0;
            while (fgets(line, sizeof(line), file) && strncmp(line, "Education:", 10) != 0) {
                sscanf(line, "%[^\n]", resumes[resume_count].experience[resumes[resume_count].exp_count]);
                resumes[resume_count].exp_count++;
            }
        } else if (strncmp(line, "Education:", 10) == 0) {
            resumes[resume_count].edu_count = 0;
            while (fgets(line, sizeof(line), file) && strncmp(line, "Skills:", 7) != 0) {
                sscanf(line, "%[^\n]", resumes[resume_count].education[resumes[resume_count].edu_count]);
                resumes[resume_count].edu_count++;
            }
        } else if (strncmp(line, "Skills:", 7) == 0) {
            sscanf(line + 7, "%[^\n]", resumes[resume_count].skills);
            resume_count++;
        }
    }

    fclose(file);

    // Display the parsed resumes
    for (int i = 0; i < resume_count; i++) {
        displayResume(resumes[i]);
    }
}

void displayResume(Resume resume) {
    printf("\n--- Resume ---\n");
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);

    printf("Experience:\n");
    for (int i = 0; i < resume.exp_count; i++) {
        printf(" - %s\n", resume.experience[i]);
    }

    printf("Education:\n");
    for (int i = 0; i < resume.edu_count; i++) {
        printf(" - %s\n", resume.education[i]);
    }

    printf("Skills: %s\n", resume.skills);
}