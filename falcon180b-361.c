//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_RESUME_LENGTH 1000

typedef struct {
    char name[MAX_WORD_LENGTH];
    char address[MAX_WORD_LENGTH];
    char phone_number[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char education[MAX_LINE_LENGTH];
    char work_experience[MAX_LINE_LENGTH];
} Resume;

Resume parse_resume(char *input_file) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    Resume resume;

    fp = fopen(input_file, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", input_file);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            token = strtok(line, ":");
            strcpy(resume.name, token);
        } else if (strncmp(line, "Address:", 8) == 0) {
            token = strtok(line, ":");
            strcpy(resume.address, token);
        } else if (strncmp(line, "Phone Number:", 14) == 0) {
            token = strtok(line, ":");
            strcpy(resume.phone_number, token);
        } else if (strncmp(line, "Email:", 5) == 0) {
            token = strtok(line, ":");
            strcpy(resume.email, token);
        } else if (strncmp(line, "Education:", 9) == 0) {
            token = strtok(line, ":");
            strcpy(resume.education, token);
        } else if (strncmp(line, "Work Experience:", 15) == 0) {
            token = strtok(line, ":");
            strcpy(resume.work_experience, token);
        }
    }

    fclose(fp);

    return resume;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    Resume resume = parse_resume(argv[1]);

    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone Number: %s\n", resume.phone_number);
    printf("Email: %s\n", resume.email);
    printf("Education: %s\n", resume.education);
    printf("Work Experience: %s\n", resume.work_experience);

    return 0;
}