//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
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
    char experience[200];
} Resume;

void parse_line(const char *line, Resume *resume) {
    if (strstr(line, "Name:") != NULL) {
        strcpy(resume->name, line + 5); // Move pointer past "Name:"
    } else if (strstr(line, "Email:") != NULL) {
        strcpy(resume->email, line + 6); // Move pointer past "Email:"
    } else if (strstr(line, "Phone:") != NULL) {
        strcpy(resume->phone, line + 6); // Move pointer past "Phone:"
    } else if (strstr(line, "Skills:") != NULL) {
        strcpy(resume->skills, line + 7); // Move pointer past "Skills:"
    } else if (strstr(line, "Experience:") != NULL) {
        strcpy(resume->experience, line + 12); // Move pointer past "Experience:"
    }
}

void print_resume(const Resume *resume) {
    printf("Resume Details:\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("------------------------------\n");
}

int main() {
    FILE *file;
    Resume resumes[MAX_RESUMES];
    char line[MAX_LINE_LENGTH];
    int count = 0;

    file = fopen("resumes.txt", "r");
    if (file == NULL) {
        printf("Could not open file 'resumes.txt'. Please make sure it exists.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        if (count >= MAX_RESUMES) {
            printf("Maximum resume limit reached.\n");
            break;
        }
        
        parse_line(line, &resumes[count]);
        
        // Move index to the next Resume after parsing
        if (strstr(line, "Experience:") != NULL) {
            count++;
        }
    }

    fclose(file);
    
    // Print parsed resumes
    for (int i = 0; i < count; i++) {
        print_resume(&resumes[i]);
    }

    return 0;
}