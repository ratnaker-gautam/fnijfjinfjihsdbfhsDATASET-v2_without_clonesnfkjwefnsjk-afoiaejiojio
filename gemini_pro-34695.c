//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structure to store a candidate's information
struct Candidate {
    char name[100];
    char email[100];
    char phone[100];
    char skills[1000];
    char experience[1000];
    char education[1000];
};

// Function to parse a resume file and extract the candidate's information
struct Candidate parseResume(char *resumeFile) {
    FILE *fp = fopen(resumeFile, "r");
    if (fp == NULL) {
        perror("Error opening resume file");
        exit(EXIT_FAILURE);
    }

    struct Candidate candidate;
    memset(&candidate, 0, sizeof(candidate));

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %s", candidate.name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %s", candidate.email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %s", candidate.phone);
        } else if (strstr(line, "Skills:") != NULL) {
            sscanf(line, "Skills: %s", candidate.skills);
        } else if (strstr(line, "Experience:") != NULL) {
            sscanf(line, "Experience: %s", candidate.experience);
        } else if (strstr(line, "Education:") != NULL) {
            sscanf(line, "Education: %s", candidate.education);
        }
    }

    fclose(fp);

    return candidate;
}

// Function to print the candidate's information
void printCandidate(struct Candidate candidate) {
    printf("Name: %s\n", candidate.name);
    printf("Email: %s\n", candidate.email);
    printf("Phone: %s\n", candidate.phone);
    printf("Skills: %s\n", candidate.skills);
    printf("Experience: %s\n", candidate.experience);
    printf("Education: %s\n", candidate.education);
}

int main() {
    char *resumeFile = "resume.txt";

    struct Candidate candidate = parseResume(resumeFile);

    printCandidate(candidate);

    return 0;
}