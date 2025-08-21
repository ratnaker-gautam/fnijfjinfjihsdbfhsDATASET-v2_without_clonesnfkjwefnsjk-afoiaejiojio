//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Struct to hold resume information
typedef struct {
    char name[50];
    char email[50];
    char phone[20];
    char education[100];
    char skills[100];
    char experience[100];
} Resume;

// Function to parse a line of text and update resume struct
void parseLine(char* line, Resume* resume) {
    char* token = strtok(line, ":");
    while(token!= NULL) {
        if(strcmp(token, "Name") == 0) {
            strcpy(resume->name, strtok(NULL, ":"));
        } else if(strcmp(token, "Email") == 0) {
            strcpy(resume->email, strtok(NULL, ":"));
        } else if(strcmp(token, "Phone") == 0) {
            strcpy(resume->phone, strtok(NULL, ":"));
        } else if(strcmp(token, "Education") == 0) {
            strcpy(resume->education, strtok(NULL, ":"));
        } else if(strcmp(token, "Skills") == 0) {
            strcpy(resume->skills, strtok(NULL, ":"));
        } else if(strcmp(token, "Experience") == 0) {
            strcpy(resume->experience, strtok(NULL, ":"));
        }
        token = strtok(NULL, ":");
    }
}

// Function to read resume file and parse lines
void readResume(FILE* file, Resume* resume) {
    char line[MAX_LINE_LENGTH];
    while(fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parseLine(line, resume);
    }
}

// Function to print resume information
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Education: %s\n", resume->education);
    printf("Skills: %s\n", resume->skills);
    printf("Experience: %s\n", resume->experience);
}

// Main function to run program
int main() {
    FILE* file = fopen("resume.txt", "r");
    if(file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    Resume resume;
    readResume(file, &resume);
    printResume(&resume);

    fclose(file);
    return 0;
}