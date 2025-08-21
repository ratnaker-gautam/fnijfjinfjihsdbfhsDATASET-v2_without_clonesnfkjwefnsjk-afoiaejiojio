//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 256
#define MAX_RESUMES 100

typedef struct {
    char name[MAX_SIZE];
    char email[MAX_SIZE];
    char phone[MAX_SIZE];
    char skills[MAX_SIZE];
    int experience_years;
} Resume;

void initializeResume(Resume *resume) {
    strcpy(resume->name, "N/A");
    strcpy(resume->email, "N/A");
    strcpy(resume->phone, "N/A");
    strcpy(resume->skills, "N/A");
    resume->experience_years = 0;
}

void parseResume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening the resume file");
        return;
    }

    char buffer[MAX_SIZE];
    
    while (fgets(buffer, MAX_SIZE, file) != NULL) {
        if (strncmp(buffer, "Name:", 5) == 0) {
            sscanf(buffer, "Name: %[^\n]", resume->name);
        } else if (strncmp(buffer, "Email:", 6) == 0) {
            sscanf(buffer, "Email: %[^\n]", resume->email);
        } else if (strncmp(buffer, "Phone:", 6) == 0) {
            sscanf(buffer, "Phone: %[^\n]", resume->phone);
        } else if (strncmp(buffer, "Skills:", 7) == 0) {
            sscanf(buffer, "Skills: %[^\n]", resume->skills);
        } else if (strncmp(buffer, "Experience:", 11) == 0) {
            sscanf(buffer, "Experience: %d", &resume->experience_years);
        }
    }

    fclose(file);
}

void printResume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %d years\n", resume->experience_years);
}

void saveResumesToFile(Resume resumes[], int count, const char *output_file) {
    FILE *file = fopen(output_file, "w");
    if (file == NULL) {
        perror("Error creating output file");
        return;
    }

    for (int i = 0; i < count; ++i) {
        fprintf(file, "Resume %d:\n", i + 1);
        fprintf(file, "Name: %s\n", resumes[i].name);
        fprintf(file, "Email: %s\n", resumes[i].email);
        fprintf(file, "Phone: %s\n", resumes[i].phone);
        fprintf(file, "Skills: %s\n", resumes[i].skills);
        fprintf(file, "Experience: %d years\n\n", resumes[i].experience_years);
    }

    fclose(file);
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    const char *files[] = {
        "resume1.txt",
        "resume2.txt",
        "resume3.txt",
        // add more resumes as needed
    };

    for (int i = 0; i < sizeof(files) / sizeof(files[0]); ++i) {
        if (resume_count >= MAX_RESUMES) {
            printf("Maximum resume limit reached.\n");
            break;
        }

        initializeResume(&resumes[resume_count]);
        parseResume(files[i], &resumes[resume_count]);
        resume_count++;
    }

    for (int i = 0; i < resume_count; ++i) {
        printResume(&resumes[i]);
        printf("---------------------\n");
    }

    saveResumesToFile(resumes, resume_count, "compiled_resumes.txt");

    return 0;
}