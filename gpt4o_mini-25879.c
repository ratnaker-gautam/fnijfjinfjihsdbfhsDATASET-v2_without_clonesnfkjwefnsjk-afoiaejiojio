//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 1024
#define MAX_RESUMES 100
#define MAX_FIELDS 10

typedef struct {
    char name[100];
    char email[100];
    char phone[15];
    char education[200];
    char experience[200];
    char skills[100];
} Resume;

void initialize_resume(Resume *resume) {
    strcpy(resume->name, "N/A");
    strcpy(resume->email, "N/A");
    strcpy(resume->phone, "N/A");
    strcpy(resume->education, "N/A");
    strcpy(resume->experience, "N/A");
    strcpy(resume->skills, "N/A");
}

void parse_line(const char *line, Resume *resume) {
    if (strstr(line, "Name:")) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:")) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:")) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Education:")) {
        sscanf(line, "Education: %[^\n]", resume->education);
    } else if (strstr(line, "Experience:")) {
        sscanf(line, "Experience: %[^\n]", resume->experience);
    } else if (strstr(line, "Skills:")) {
        sscanf(line, "Skills: %[^\n]", resume->skills);
    }
}

void print_resume(const Resume *resume) {
    printf("Resume:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
    printf("Skills: %s\n", resume->skills);
    printf("---------------------------\n");
}

int main() {
    FILE *file;
    char buffer[MAX_BUFFER];
    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    file = fopen("resumes.txt", "r");
    if (!file) {
        fprintf(stderr, "Error opening file.\n");
        return EXIT_FAILURE;
    }

    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        if (buffer[0] == '\n') {
            resume_count++;
            if (resume_count >= MAX_RESUMES) {
                fprintf(stderr, "Exceeded maximum number of resumes.\n");
                break;
            }
            initialize_resume(&resumes[resume_count]);
            continue;
        }
        parse_line(buffer, &resumes[resume_count]);
    }
    
    fclose(file);
    
    printf("Parsed %d resumes:\n", resume_count + 1);
    for (int i = 0; i <= resume_count; i++) {
        print_resume(&resumes[i]);
    }
    
    return EXIT_SUCCESS;
}