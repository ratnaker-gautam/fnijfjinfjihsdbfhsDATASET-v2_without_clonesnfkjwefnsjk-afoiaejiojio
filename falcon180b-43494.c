//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 1000
#define MAX_TOKEN_SIZE 64

// Struct to hold the resume data
typedef struct {
    char name[MAX_TOKEN_SIZE];
    char position[MAX_TOKEN_SIZE];
    char company[MAX_TOKEN_SIZE];
    char location[MAX_TOKEN_SIZE];
    char date[MAX_TOKEN_SIZE];
    char education[MAX_TOKEN_SIZE];
} Resume;

// Function to parse the resume
void parseResume(Resume *resume, char *line) {
    char *token = strtok(line, ":");
    while (token!= NULL) {
        switch (token[0]) {
            case 'N':
                strcpy(resume->name, token + 1);
                break;
            case 'P':
                strcpy(resume->position, token + 1);
                break;
            case 'C':
                strcpy(resume->company, token + 1);
                break;
            case 'L':
                strcpy(resume->location, token + 1);
                break;
            case 'D':
                strcpy(resume->date, token + 1);
                break;
            case 'E':
                strcpy(resume->education, token + 1);
                break;
            default:
                break;
        }
        token = strtok(NULL, ":");
    }
}

// Function to print the resume
void printResume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Position: %s\n", resume->position);
    printf("Company: %s\n", resume->company);
    printf("Location: %s\n", resume->location);
    printf("Date: %s\n", resume->date);
    printf("Education: %s\n", resume->education);
}

// Function to read the resume file
void readResume(Resume *resume, FILE *file) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        parseResume(resume, line);
    }
}

int main() {
    Resume resume;
    FILE *file = fopen("resume.txt", "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    readResume(&resume, file);
    printResume(&resume);

    fclose(file);
    return 0;
}