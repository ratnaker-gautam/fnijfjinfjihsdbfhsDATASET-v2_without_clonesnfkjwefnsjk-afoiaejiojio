//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a name, education, and experience field
#define MAX_NAME_LENGTH 100
#define MAX_EDUCATION_LENGTH 200
#define MAX_EXPERIENCE_LENGTH 300

// Define the structure for a resume
typedef struct {
    char name[MAX_NAME_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

// Function to parse a line of text and extract the relevant information
void parseLine(char* line, Resume* resume) {
    char* token = strtok(line, ":");
    if (token == NULL) {
        return;
    }

    if (strcmp(token, "Name") == 0) {
        strcpy(resume->name, strtok(NULL, ":"));
    } else if (strcmp(token, "Education") == 0) {
        strcpy(resume->education, strtok(NULL, ":"));
    } else if (strcmp(token, "Experience") == 0) {
        strcpy(resume->experience, strtok(NULL, ":"));
    }
}

// Function to read a resume file and extract the relevant information
void readResumeFile(FILE* file, Resume* resume) {
    char line[MAX_EXPERIENCE_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        parseLine(line, resume);
    }
}

// Function to write a resume to a file
void writeResumeFile(FILE* file, Resume* resume) {
    fprintf(file, "Name: %s\n", resume->name);
    fprintf(file, "Education: %s\n", resume->education);
    fprintf(file, "Experience: %s\n", resume->experience);
}

// Main function to parse a resume file and write the extracted information to another file
int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE* outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    Resume resume;
    readResumeFile(inputFile, &resume);
    writeResumeFile(outputFile, &resume);

    fclose(inputFile);
    fclose(outputFile);
    return 0;
}