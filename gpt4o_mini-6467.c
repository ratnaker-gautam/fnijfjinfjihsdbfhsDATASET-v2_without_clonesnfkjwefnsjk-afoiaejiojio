//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char education[100];
    char experience[200];
} Resume;

void parse_line(char* line, Resume* resume) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Education:") != NULL) {
        sscanf(line, "Education: %[^\n]", resume->education);
    } else if (strstr(line, "Experience:") != NULL) {
        sscanf(line, "Experience: %[^\n]", resume->experience);
    }
}

void print_resume(const Resume* resume) {
    printf("Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
    printf("\n");
}

void save_resumes(const Resume resumes[], int count) {
    FILE* file = fopen("resumes.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open resumes.txt for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "Resume %d:\n", i + 1);
        fprintf(file, "Name: %s\n", resumes[i].name);
        fprintf(file, "Email: %s\n", resumes[i].email);
        fprintf(file, "Phone: %s\n", resumes[i].phone);
        fprintf(file, "Education: %s\n", resumes[i].education);
        fprintf(file, "Experience: %s\n", resumes[i].experience);
        fprintf(file, "\n");
    }

    fclose(file);
    printf("Resumes saved to resumes.txt\n");
}

int main() {
    FILE* file = fopen("resumes.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open resumes.txt for reading.\n");
        return 1;
    }

    Resume resumes[MAX_RESUMES];
    char line[MAX_LINE_LENGTH];
    int resume_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == '\n') continue; // Skip empty lines
        
        if (resume_count < MAX_RESUMES) {
            parse_line(line, &resumes[resume_count]);
            if (strstr(line, "Experience:") != NULL) { // Assume last line of a resume contains experience
                resume_count++;
            }
        }
    }

    fclose(file);

    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
    }

    save_resumes(resumes, resume_count);
    return 0;
}