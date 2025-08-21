//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 32

typedef struct {
    char name[MAX_WORD_SIZE];
    char email[MAX_WORD_SIZE];
    char phone[MAX_WORD_SIZE];
    char address[MAX_LINE_SIZE];
    char education[MAX_LINE_SIZE];
    char experience[MAX_LINE_SIZE];
} Resume;

Resume parse_resume(char *filename) {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    char delimiter = ',';
    char *token = NULL;
    Resume resume = {0};

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        token = strtok(line, ",");
        if (token!= NULL) {
            strcpy(resume.name, token);
        }
        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(resume.email, token);
        }
        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(resume.phone, token);
        }
        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(resume.address, token);
        }
        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(resume.education, token);
        }
        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(resume.experience, token);
        }
    }

    fclose(fp);
    return resume;
}

int main(int argc, char *argv[]) {
    Resume resume;

    if (argc == 1) {
        printf("Error: No filename specified\n");
        exit(1);
    }

    resume = parse_resume(argv[1]);
    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    return 0;
}