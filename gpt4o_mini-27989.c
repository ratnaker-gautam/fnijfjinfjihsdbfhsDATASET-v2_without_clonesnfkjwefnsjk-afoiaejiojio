//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SECTIONS 10

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char degree[50];
    char university[50];
    char year[10];
    char jobTitle[50];
    char company[50];
    char duration[20];
    char skills[5][50];
    int skillCount;
} Resume;

void parsePersonalInfo(FILE *file, Resume *resume);
void parseEducation(FILE *file, Resume *resume);
void parseExperience(FILE *file, Resume *resume);
void parseSkills(FILE *file, Resume *resume);
void parseSection(FILE *file, Resume *resume, const char *sectionName);

int main() {
    Resume resume;
    resume.skillCount = 0;
    FILE *file = fopen("resume.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Could not open resume.txt\n");
        return EXIT_FAILURE;
    }

    parseSection(file, &resume, "Personal Information");
    parseSection(file, &resume, "Education");
    parseSection(file, &resume, "Experience");
    parseSection(file, &resume, "Skills");

    fclose(file);

    // Output parsed information
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Degree: %s\n", resume.degree);
    printf("University: %s\n", resume.university);
    printf("Year: %s\n", resume.year);
    printf("Job Title: %s\n", resume.jobTitle);
    printf("Company: %s\n", resume.company);
    printf("Duration: %s\n", resume.duration);
    printf("Skills: ");
    for (int i = 0; i < resume.skillCount; i++) {
        printf("%s ", resume.skills[i]);
    }
    printf("\n");

    return EXIT_SUCCESS;
}

void parseSection(FILE *file, Resume *resume, const char *sectionName) {
    char line[MAX_LINE_LENGTH];
    int inSection = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (strcmp(line, "\n") == 0) continue;

        if (strstr(line, sectionName) != NULL) {
            inSection = 1;
            continue;
        }

        if (inSection) {
            if (strstr(line, "Personal Information") || strstr(line, "Education") || 
                strstr(line, "Experience") || strstr(line, "Skills")) {
                break; // Exit if new section starts
            }
            if (strcmp(sectionName, "Personal Information") == 0) {
                sscanf(line, "Name: %[^\n]", resume->name);
                sscanf(line, "Email: %[^\n]", resume->email);
                sscanf(line, "Phone: %[^\n]", resume->phone);
            } else if (strcmp(sectionName, "Education") == 0) {
                sscanf(line, "Degree: %[^\n]", resume->degree);
                sscanf(line, "University: %[^\n]", resume->university);
                sscanf(line, "Year: %[^\n]", resume->year);
            } else if (strcmp(sectionName, "Experience") == 0) {
                sscanf(line, "Job Title: %[^\n]", resume->jobTitle);
                sscanf(line, "Company: %[^\n]", resume->company);
                sscanf(line, "Duration: %[^\n]", resume->duration);
            } else if (strcmp(sectionName, "Skills") == 0) {
                sscanf(line, "- %[^\n]", resume->skills[resume->skillCount++]);
            }
        }
    }
}