//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1000

// Struct to store resume data
typedef struct {
    char name[50];
    char email[100];
    char phone[20];
    char address[200];
    char education[200];
    char experience[500];
    char skills[200];
} Resume;

// Function to parse a line of text
void parseLine(char* line, Resume* resume) {
    char* token = strtok(line, ":");
    if (token!= NULL) {
        strcpy(resume->name, token);
    }
    token = strtok(NULL, ":");
    if (token!= NULL) {
        strcpy(resume->email, token);
    }
    token = strtok(NULL, ":");
    if (token!= NULL) {
        strcpy(resume->phone, token);
    }
    token = strtok(NULL, ":");
    if (token!= NULL) {
        strcpy(resume->address, token);
    }
    token = strtok(NULL, ":");
    if (token!= NULL) {
        strcpy(resume->education, token);
    }
    token = strtok(NULL, ":");
    if (token!= NULL) {
        strcpy(resume->experience, token);
    }
    token = strtok(NULL, ":");
    if (token!= NULL) {
        strcpy(resume->skills, token);
    }
}

// Function to read a resume from a file
void readResume(FILE* file, Resume* resume) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        parseLine(line, resume);
    }
}

// Function to print a resume
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
    printf("Skills: %s\n", resume->skills);
}

// Main function
int main() {
    Resume resume;
    FILE* file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    readResume(file, &resume);
    printResume(&resume);
    fclose(file);
    return 0;
}