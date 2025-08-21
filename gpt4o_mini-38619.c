//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RESUMES 10
#define MAX_LEN 256

typedef struct {
    char name[MAX_LEN];
    char skills[MAX_LEN];
    char experience[MAX_LEN];
    char contact[MAX_LEN];
} Resume;

void inputResume(Resume *resume) {
    printf("Enter character's name (like Romeo or Juliet): ");
    fgets(resume->name, MAX_LEN, stdin);
    resume->name[strcspn(resume->name, "\n")] = 0; // Remove newline

    printf("Enter character's skills (e.g., Love, Poetry): ");
    fgets(resume->skills, MAX_LEN, stdin);
    resume->skills[strcspn(resume->skills, "\n")] = 0; // Remove newline

    printf("Enter character's experience (e.g., Experience with love): ");
    fgets(resume->experience, MAX_LEN, stdin);
    resume->experience[strcspn(resume->experience, "\n")] = 0; // Remove newline

    printf("Enter character's contact (e.g., email or number): ");
    fgets(resume->contact, MAX_LEN, stdin);
    resume->contact[strcspn(resume->contact, "\n")] = 0; // Remove newline
}

void displayResume(Resume resume) {
    printf("\nName: %s\n", resume.name);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Contact: %s\n", resume.contact);
}

void parseAndFindLove(Resume resumes[], int count) {
    printf("\nLet us find the one true love among the resumes!\n");
    for (int i = 0; i < count; i++) {
        if (strstr(resumes[i].skills, "Love")) {
            printf("%s has the skills for love!\n", resumes[i].name);
        } else {
            printf("%s has not mentioned love... Alas!\n", resumes[i].name);
        }
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resumeCount = 0;

    printf("Welcome to the Romeo & Juliet Resume Parser!\n");
    printf("How many resumes shall we gather? (max %d) ", MAX_RESUMES);
    scanf("%d%*c", &resumeCount);

    if (resumeCount > MAX_RESUMES) {
        printf("Too many resumes! We only accept %d.\n", MAX_RESUMES);
        return 1;
    }

    for (int i = 0; i < resumeCount; i++) {
        printf("\n--- Enter resume %d ---\n", i + 1);
        inputResume(&resumes[i]);
    }

    printf("\n--- Displaying All Resumes ---\n");
    for (int i = 0; i < resumeCount; i++) {
        displayResume(resumes[i]);
    }

    parseAndFindLove(resumes, resumeCount);

    printf("\nAlas! The resumes are processed. Love be with you!\n");
    return 0;
}