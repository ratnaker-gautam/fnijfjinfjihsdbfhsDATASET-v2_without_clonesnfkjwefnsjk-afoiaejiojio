//Code Llama-13B DATASET v1.0 Category: Resume Parsing System ; Style: Ken Thompson
// Ken Thompson-style C Resume Parsing System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 30
#define MAX_SKILLS_LEN 100
#define MAX_WORK_EXP_LEN 100

// Structure to store information about a candidate
struct Candidate {
    char name[MAX_NAME_LEN];
    char skills[MAX_SKILLS_LEN];
    char work_exp[MAX_WORK_EXP_LEN];
};

// Function to parse a resume and store information in a Candidate structure
void parse_resume(char *resume_text, struct Candidate *candidate) {
    // Initialize candidate information
    strcpy(candidate->name, "");
    strcpy(candidate->skills, "");
    strcpy(candidate->work_exp, "");

    // Read resume line by line
    char line[100];
    while (fgets(line, 100, resume_text)) {
        // Check if line contains candidate name
        if (strstr(line, "NAME:") != NULL) {
            strcpy(candidate->name, line + strlen("NAME:"));
        }
        // Check if line contains candidate skills
        if (strstr(line, "SKILLS:") != NULL) {
            strcpy(candidate->skills, line + strlen("SKILLS:"));
        }
        // Check if line contains candidate work experience
        if (strstr(line, "WORK EXPERIENCE:") != NULL) {
            strcpy(candidate->work_exp, line + strlen("WORK EXPERIENCE:"));
        }
    }
}

int main() {
    // Open resume file
    FILE *resume_file = fopen("resume.txt", "r");

    // Read resume text into a string
    char resume_text[1000];
    fread(resume_text, 1, 1000, resume_file);

    // Parse resume text
    struct Candidate candidate;
    parse_resume(resume_text, &candidate);

    // Print candidate information
    printf("Name: %s\n", candidate.name);
    printf("Skills: %s\n", candidate.skills);
    printf("Work Experience: %s\n", candidate.work_exp);

    return 0;
}