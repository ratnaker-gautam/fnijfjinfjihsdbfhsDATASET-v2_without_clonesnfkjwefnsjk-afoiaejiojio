//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char skills[1000];
    char experience[1000];
    char education[1000];
} Resume;

void parse_resume(Resume *resume, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), fp)) {
        if (strstr(buffer, "Name:")) {
            sscanf(buffer, "Name: %s", resume->name);
        } else if (strstr(buffer, "Email:")) {
            sscanf(buffer, "Email: %s", resume->email);
        } else if (strstr(buffer, "Phone:")) {
            sscanf(buffer, "Phone: %s", resume->phone);
        } else if (strstr(buffer, "Skills:")) {
            sscanf(buffer, "Skills: %s", resume->skills);
        } else if (strstr(buffer, "Experience:")) {
            sscanf(buffer, "Experience: %s", resume->experience);
        } else if (strstr(buffer, "Education:")) {
            sscanf(buffer, "Education: %s", resume->education);
        }
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <resume_file>", argv[0]);
        exit(1);
    }

    Resume resume;
    parse_resume(&resume, argv[1]);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Skills: %s\n", resume.skills);
    printf("Experience: %s\n", resume.experience);
    printf("Education: %s\n", resume.education);

    return 0;
}