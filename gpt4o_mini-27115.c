//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char education[100];
    char skills[200];
    char experience[200];
} Resume;

void parseResume(const char *line, Resume *resume) {
    char *token;
    char *line_copy = strdup(line);
    
    // Parse Name
    token = strtok(line_copy, ",");
    if (token) {
        strcpy(resume->name, token);
    }
    
    // Parse Email
    token = strtok(NULL, ",");
    if (token) {
        strcpy(resume->email, token);
    }
    
    // Parse Phone
    token = strtok(NULL, ",");
    if (token) {
        strcpy(resume->phone, token);
    }
    
    // Parse Education
    token = strtok(NULL, ",");
    if (token) {
        strcpy(resume->education, token);
    }
    
    // Parse Skills
    token = strtok(NULL, ",");
    if (token) {
        strcpy(resume->skills, token);
    }
   
    // Parse Experience
    token = strtok(NULL, ",");
    if (token) {
        strcpy(resume->experience, token);
    }

    free(line_copy);
}

void displayResume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("\n");
}

void loadResumes(const char *filename, Resume resumes[], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    *count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (*count >= MAX_RESUMES) {
            printf("Maximum number of resumes reached.\n");
            break;
        }
        line[strcspn(line, "\n")] = 0; // Remove newline at the end
        parseResume(line, &resumes[*count]);
        (*count)++;
    }

    fclose(file);
}

void searchBySkill(const Resume resumes[], int count, const char *skill) {
    printf("Resumes with skill: %s\n", skill);
    for (int i = 0; i < count; i++) {
        if (strstr(resumes[i].skills, skill)) {
            displayResume(&resumes[i]);
        }
    }
}

void sortResumesByName(Resume resumes[], int count) {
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

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;
    const char *filename = "resumes.txt";

    loadResumes(filename, resumes, &resumeCount);
    
    printf("All Resumes:\n\n");
    for (int i = 0; i < resumeCount; i++) {
        displayResume(&resumes[i]);
    }

    printf("Sorting resumes by name...\n");
    sortResumesByName(resumes, resumeCount);
    
    printf("Sorted Resumes:\n\n");
    for (int i = 0; i < resumeCount; i++) {
        displayResume(&resumes[i]);
    }

    char skillToSearch[50];
    printf("Enter a skill to search: ");
    fgets(skillToSearch, sizeof(skillToSearch), stdin);
    skillToSearch[strcspn(skillToSearch, "\n")] = 0; // Remove newline at the end

    searchBySkill(resumes, resumeCount, skillToSearch);

    return 0;
}