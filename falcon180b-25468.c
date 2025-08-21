//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Struct to hold resume data
typedef struct {
    char name[64];
    char email[64];
    char phone[16];
    char address[128];
    char education[128];
    char experience[1024];
} Resume;

// Function to parse a line of text and update the resume struct
void parse_line(char* line, Resume* resume) {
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
}

// Function to read a resume file and parse its contents
void read_resume_file(char* filename, Resume* resume) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parse_line(line, resume);
    }

    fclose(file);
}

// Function to print the resume data
void print_resume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    Resume resume;
    read_resume_file("resume.txt", &resume);
    print_resume(&resume);

    return 0;
}