//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_SIZE 100

// Data structure to store parsed resume information
typedef struct {
    char name[MAX_WORD_SIZE];
    char email[MAX_WORD_SIZE];
    char phone[MAX_WORD_SIZE];
    char address[MAX_WORD_SIZE];
    char education[MAX_WORD_SIZE];
    char experience[MAX_WORD_SIZE];
} Resume;

// Function to parse a single line of the resume
void parseLine(char* line, Resume* resume) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        if (strcmp(word, "Name:") == 0) {
            strcpy(resume->name, strtok(NULL, " "));
        } else if (strcmp(word, "Email:") == 0) {
            strcpy(resume->email, strtok(NULL, " "));
        } else if (strcmp(word, "Phone:") == 0) {
            strcpy(resume->phone, strtok(NULL, " "));
        } else if (strcmp(word, "Address:") == 0) {
            strcpy(resume->address, strtok(NULL, " "));
        } else if (strcmp(word, "Education:") == 0) {
            strcpy(resume->education, strtok(NULL, " "));
        } else if (strcmp(word, "Experience:") == 0) {
            strcpy(resume->experience, strtok(NULL, " "));
        }
        word = strtok(NULL, " ");
    }
}

// Function to print the parsed resume information
void printResume(Resume* resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Education: %s\n", resume->education);
    printf("Experience: %s\n", resume->experience);
}

// Main function to read the resume file and parse the information
int main() {
    FILE* file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    Resume resume;
    char line[MAX_WORD_SIZE];
    while (fgets(line, MAX_WORD_SIZE, file)!= NULL) {
        parseLine(line, &resume);
    }

    printResume(&resume);

    fclose(file);
    return 0;
}