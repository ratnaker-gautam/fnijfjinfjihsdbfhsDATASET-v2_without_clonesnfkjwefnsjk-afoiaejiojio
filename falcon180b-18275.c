//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Struct to hold resume data
typedef struct {
    char name[50];
    char email[100];
    char phone[20];
    char address[100];
    char education[100];
    char experience[100];
} Resume;

// Function to parse a line of text and update resume struct
void parseLine(char* line, Resume* resume) {
    // Check for name
    if (strstr(line, "Name:")!= NULL) {
        strcpy(resume->name, line + strlen("Name:"));
    }
    // Check for email
    else if (strstr(line, "Email:")!= NULL) {
        strcpy(resume->email, line + strlen("Email:"));
    }
    // Check for phone
    else if (strstr(line, "Phone:")!= NULL) {
        strcpy(resume->phone, line + strlen("Phone:"));
    }
    // Check for address
    else if (strstr(line, "Address:")!= NULL) {
        strcpy(resume->address, line + strlen("Address:"));
    }
    // Check for education
    else if (strstr(line, "Education:")!= NULL) {
        strcpy(resume->education, line + strlen("Education:"));
    }
    // Check for experience
    else if (strstr(line, "Experience:")!= NULL) {
        strcpy(resume->experience, line + strlen("Experience:"));
    }
}

// Function to read a file and parse each line
void readFile(FILE* file, Resume* resume) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        parseLine(line, resume);
    }
}

int main() {
    FILE* file;
    file = fopen("resume.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    Resume resume;
    readFile(file, &resume);

    printf("Name: %s\n", resume.name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);
    printf("Education: %s\n", resume.education);
    printf("Experience: %s\n", resume.experience);

    fclose(file);
    return 0;
}