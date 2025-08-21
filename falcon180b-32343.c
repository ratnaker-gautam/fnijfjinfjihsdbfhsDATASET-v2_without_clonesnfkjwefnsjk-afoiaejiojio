//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 100

typedef struct {
    char fieldName[MAX_LINE_LENGTH];
    char fieldValue[MAX_LINE_LENGTH];
} Field;

typedef struct {
    int numFields;
    Field fields[MAX_NUM_FIELDS];
} Resume;

Resume parseResume(FILE *fp) {
    Resume resume = {0};
    char line[MAX_LINE_LENGTH];
    char delimiter = ':';
    char *token;
    int i = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(resume.fields[i].fieldName, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            continue;
        }
        strcpy(resume.fields[i].fieldValue, token);
        i++;
        if (i >= MAX_NUM_FIELDS) {
            break;
        }
    }
    resume.numFields = i;

    return resume;
}

void printResume(Resume resume) {
    int i;

    printf("Name: %s\n", resume.fields[0].fieldValue);
    printf("Email: %s\n", resume.fields[1].fieldValue);
    printf("Phone: %s\n", resume.fields[2].fieldValue);
    printf("Education: %s\n", resume.fields[3].fieldValue);
    printf("Experience: %s\n", resume.fields[4].fieldValue);
    printf("Skills: %s\n", resume.fields[5].fieldValue);
}

int main() {
    FILE *fp;
    Resume resume;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    resume = parseResume(fp);
    printResume(resume);

    fclose(fp);
    return 0;
}