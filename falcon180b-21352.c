//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64
#define MAX_NAME_LEN 64
#define MAX_EDUCATION_LEN 256
#define MAX_EXPERIENCE_LEN 1024

// Struct to hold parsed resume data
typedef struct {
    char name[MAX_NAME_LEN];
    char education[MAX_EDUCATION_LEN];
    char experience[MAX_EXPERIENCE_LEN];
} Resume;

// Function to parse a line of text and extract relevant information
void parseLine(char* line, Resume* resume) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        if (strcmp(word, "Name:") == 0) {
            strcpy(resume->name, strtok(NULL, " "));
        } else if (strcmp(word, "Education:") == 0) {
            strcpy(resume->education, strtok(NULL, " "));
        } else if (strcmp(word, "Experience:") == 0) {
            strcpy(resume->experience, strtok(NULL, " "));
        }
        word = strtok(NULL, " ");
    }
}

// Function to read a resume file and parse its contents
void parseResumeFile(FILE* file, Resume* resume) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        parseLine(line, resume);
    }
}

// Function to print parsed resume data
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

int main() {
    FILE* file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Resume resume;
    parseResumeFile(file, &resume);

    printResume(&resume);

    fclose(file);
    return 0;
}