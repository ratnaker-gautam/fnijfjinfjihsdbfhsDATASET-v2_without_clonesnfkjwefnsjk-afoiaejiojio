//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 128

// Struct to hold resume data
typedef struct {
    char name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char phone[MAX_WORD_LENGTH];
    int experience;
    int education;
} Resume;

// Function to parse a line of text and extract key/value pairs
void parseLine(char* line, char* key, char* value, int maxLength) {
    char* token = strtok(line, ":");
    while (token!= NULL) {
        if (strcmp(token, key) == 0) {
            strncpy(value, strtok(NULL, ":"), maxLength);
            break;
        }
        token = strtok(NULL, ":");
    }
}

// Function to print resume data
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Experience: %d\n", resume->experience);
    printf("Education: %d\n", resume->education);
}

int main(int argc, char** argv) {
    FILE* resumeFile = fopen("resume.txt", "r");
    if (resumeFile == NULL) {
        printf("Error opening resume file.\n");
        return 1;
    }

    Resume resume = {0};

    // Read name, email, and phone number from header
    char headerLine[MAX_LINE_LENGTH];
    if (fgets(headerLine, MAX_LINE_LENGTH, resumeFile) == NULL) {
        printf("Error reading header.\n");
        fclose(resumeFile);
        return 1;
    }
    parseLine(headerLine, "Name", resume.name, MAX_WORD_LENGTH);
    parseLine(headerLine, "Email", resume.email, MAX_WORD_LENGTH);
    parseLine(headerLine, "Phone", resume.phone, MAX_WORD_LENGTH);

    // Read experience and education from body
    char bodyLine[MAX_LINE_LENGTH];
    while (fgets(bodyLine, MAX_LINE_LENGTH, resumeFile)!= NULL) {
        parseLine(bodyLine, "Experience", &resume.experience, 1);
        parseLine(bodyLine, "Education", &resume.education, 1);
    }

    fclose(resumeFile);

    printResume(&resume);

    return 0;
}