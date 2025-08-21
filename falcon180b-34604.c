//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char name[100];
    char email[100];
    char phone[20];
    char address[200];
    char skills[500];
    int experience;
    int education;
} Candidate;

void readFile(FILE *file, Candidate *candidate) {
    char line[1000];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            strcpy(candidate->name, line + 6);
        } else if (strstr(line, "Email:")!= NULL) {
            strcpy(candidate->email, line + 7);
        } else if (strstr(line, "Phone:")!= NULL) {
            strcpy(candidate->phone, line + 7);
        } else if (strstr(line, "Address:")!= NULL) {
            strcpy(candidate->address, line + 9);
        } else if (strstr(line, "Skills:")!= NULL) {
            strcpy(candidate->skills, line + 7);
        } else if (strstr(line, "Experience:")!= NULL) {
            candidate->experience = atoi(line + 11);
        } else if (strstr(line, "Education:")!= NULL) {
            candidate->education = atoi(line + 10);
        }
    }
}

int main() {
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("File not found\n");
        return 1;
    }
    Candidate candidate;
    readFile(file, &candidate);
    printf("Name: %s\n", candidate.name);
    printf("Email: %s\n", candidate.email);
    printf("Phone: %s\n", candidate.phone);
    printf("Address: %s\n", candidate.address);
    printf("Skills: %s\n", candidate.skills);
    printf("Experience: %d\n", candidate.experience);
    printf("Education: %d\n", candidate.education);
    fclose(file);
    return 0;
}