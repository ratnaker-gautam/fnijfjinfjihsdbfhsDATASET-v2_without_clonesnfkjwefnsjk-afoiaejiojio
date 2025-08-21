//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LENGTH 1024

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char education[100];
    char skills[100];
    char experience[200];
} Resume;

void parse_line(const char *line, Resume *resume) {
    if (strstr(line, "Name:") != NULL) {
        sscanf(line, "Name: %[^\n]", resume->name);
    } else if (strstr(line, "Email:") != NULL) {
        sscanf(line, "Email: %[^\n]", resume->email);
    } else if (strstr(line, "Phone:") != NULL) {
        sscanf(line, "Phone: %[^\n]", resume->phone);
    } else if (strstr(line, "Education:") != NULL) {
        sscanf(line, "Education: %[^\n]", resume->education);
    } else if (strstr(line, "Skills:") != NULL) {
        sscanf(line, "Skills: %[^\n]", resume->skills);
    } else if (strstr(line, "Experience:") != NULL) {
        sscanf(line, "Experience: %[^\n]", resume->experience);
    }
}

void display_resume(const Resume *resume) {
    printf("-------------------- Resume --------------------\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
    printf("-------------------------------------------------\n");
}

int read_resumes(const char *filename, Resume *resumes, int max_resumes) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    char line[MAX_LENGTH];
    int count = 0;
    Resume resume;

    while (fgets(line, sizeof(line), file) && count < max_resumes) {
        if (strstr(line, "Name:") != NULL && count > 0) {
            resumes[count - 1] = resume;  // Save the previous resume
            memset(&resume, 0, sizeof(resume)); // Reset resume for new entry
        }
        parse_line(line, &resume);
        
        if (strstr(line, "Experience:") != NULL) {
            resumes[count++] = resume;  // Save the last resume
        }
    }
    
    if (count > 0) {
        resumes[count] = resume;  // Save the last resume
    }

    fclose(file);
    return count;
}

int main() {
    Resume resumes[MAX_RESUMES];
    int count = read_resumes("resumes.txt", resumes, MAX_RESUMES);

    if (count < 0) {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < count; i++) {
        display_resume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}