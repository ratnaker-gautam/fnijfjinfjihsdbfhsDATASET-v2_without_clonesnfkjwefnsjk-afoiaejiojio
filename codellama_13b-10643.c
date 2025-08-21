//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: cheerful
// Cheerful C Resume Parsing System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[100];
} Resume;

void parse_resume(char *file_name) {
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", file_name);
        return;
    }

    Resume resume;
    memset(&resume, 0, sizeof(resume));

    char line[100];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "Name:")) {
            sscanf(line, "%*s %s", resume.name);
        } else if (strstr(line, "Email:")) {
            sscanf(line, "%*s %s", resume.email);
        } else if (strstr(line, "Phone:")) {
            sscanf(line, "%*s %s", resume.phone);
        } else if (strstr(line, "Skills:")) {
            sscanf(line, "%*s %s", resume.skills);
        }
    }

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Skills: %s\n", resume.skills);

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    parse_resume(argv[1]);

    return 0;
}