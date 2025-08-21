//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 50
#define EXPERIENCE_LENGTH 200
#define SKILLS_LENGTH 200

typedef struct {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
    char experience[EXPERIENCE_LENGTH];
    char skills[SKILLS_LENGTH];
} Resume;

void parseResume(const char* filename, Resume* r) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    // Example parsing logic (each field on a new line)
    fgets(r->name, sizeof(r->name), file);
    fgets(r->email, sizeof(r->email), file);
    fgets(r->experience, sizeof(r->experience), file);
    fgets(r->skills, sizeof(r->skills), file);

    // Remove newline characters from strings
    r->name[strcspn(r->name, "\n")] = '\0';
    r->email[strcspn(r->email, "\n")] = '\0';
    r->experience[strcspn(r->experience, "\n")] = '\0';
    r->skills[strcspn(r->skills, "\n")] = '\0';

    fclose(file);
}

void printResume(const Resume* r) {
    printf("Name: %s\n", r->name);
    printf("Email: %s\n", r->email);
    printf("Experience: %s\n", r->experience);
    printf("Skills: %s\n", r->skills);
}

void loadResumes(const char** filenames, int count, Resume* resumes) {
    for (int i = 0; i < count; i++) {
        parseResume(filenames[i], &resumes[i]);
    }
}

void sortResumesByName(Resume* resumes, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(resumes[i].name, resumes[j].name) > 0) {
                Resume temp = resumes[i];
                resumes[i] = resumes[j];
                resumes[j] = temp;
            }
        }
    }
}

void searchBySkill(const Resume* resumes, int count, const char* skill) {
    printf("Searching for resumes with skill: %s\n", skill);
    for (int i = 0; i < count; i++) {
        if (strstr(resumes[i].skills, skill)) {
            printResume(&resumes[i]);
            printf("\n");
        }
    }
}

int main() {
    const char* resumeFiles[MAX_RESUMES] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt",
        "resume4.txt",
        "resume5.txt"
    };

    Resume resumes[MAX_RESUMES];
    int resumeCount = sizeof(resumeFiles) / sizeof(resumeFiles[0]);

    loadResumes(resumeFiles, resumeCount, resumes);
    sortResumesByName(resumes, resumeCount);

    printf("Sorted Resumes:\n");
    for (int i = 0; i < resumeCount; i++) {
        printResume(&resumes[i]);
        printf("\n");
    }

    char skillToSearch[20];
    printf("Enter a skill to search for: ");
    fgets(skillToSearch, sizeof(skillToSearch), stdin);
    skillToSearch[strcspn(skillToSearch, "\n")] = '\0'; // Remove newline

    searchBySkill(resumes, resumeCount, skillToSearch);

    return 0;
}