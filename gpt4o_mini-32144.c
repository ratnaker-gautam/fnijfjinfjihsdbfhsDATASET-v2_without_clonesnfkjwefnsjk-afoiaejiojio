//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_RESUMES 100

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char education[100];
    char experience[100];
    char skills[100];
} Resume;

// Function to parse a single resume from a given string
Resume parseResume(char *resumeString) {
    Resume resume;
    char *line;

    // Initialize fields
    strcpy(resume.name, "N/A");
    strcpy(resume.email, "N/A");
    strcpy(resume.phone, "N/A");
    strcpy(resume.education, "N/A");
    strcpy(resume.experience, "N/A");
    strcpy(resume.skills, "N/A");

    line = strtok(resumeString, "\n");
    while (line != NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(resume.name, line + 6);
        } else if (strncmp(line, "Email:", 6) == 0) {
            strcpy(resume.email, line + 7);
        } else if (strncmp(line, "Phone:", 6) == 0) {
            strcpy(resume.phone, line + 7);
        } else if (strncmp(line, "Education:", 11) == 0) {
            strcpy(resume.education, line + 12);
        } else if (strncmp(line, "Experience:", 11) == 0) {
            strcpy(resume.experience, line + 12);
        } else if (strncmp(line, "Skills:", 6) == 0) {
            strcpy(resume.skills, line + 7);
        }
        line = strtok(NULL, "\n");
    }

    return resume;
}

// Function to display parsed resume
void displayResume(Resume resume) {
    printf("Parsed Resume:\n");
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);
    printf("Skills: %s\n\n", resume.skills);
}

// Function to read resumes from file
int readResumesFromFile(const char *filename, Resume resumes[], int max_resumes) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    char resume_string[MAX_LINE_LENGTH * 10]; // Assume resume will not exceed 10 lines
    int resume_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        if (strcmp(line, "NEW_RESUME\n") == 0) {
            if (resume_count < max_resumes) {
                // Parse and store the next resume
                resume_string[0] = '\0'; // Clear the resume string
                while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
                    if (strcmp(line, "END_RESUME\n") == 0) {
                        break; // End of current resume
                    }
                    strcat(resume_string, line); // Append to the resume string
                }
                resumes[resume_count++] = parseResume(resume_string);
            }
        }
    }

    fclose(file);
    return resume_count;
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = readResumesFromFile("resumes.txt", resumes, MAX_RESUMES);

    if (resume_count > 0) {
        printf("%d resumes parsed successfully:\n\n", resume_count);
        for (int i = 0; i < resume_count; i++) {
            displayResume(resumes[i]);
        }
    } else {
        printf("No resumes parsed or an error occurred.\n");
    }

    return 0;
}