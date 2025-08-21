//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char name[100];
    char address[200];
    char phone[20];
    char email[50];
    char education[200];
    char experience[200];
} Candidate;

void read_file(FILE *file, Candidate *candidate) {
    char line[200];
    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            strcpy(candidate->name, line);
            strcpy(candidate->name, strtok(candidate->name, ":"));
        } else if (strstr(line, "Address:")!= NULL) {
            strcpy(candidate->address, line);
            strcpy(candidate->address, strtok(candidate->address, ":"));
        } else if (strstr(line, "Phone:")!= NULL) {
            strcpy(candidate->phone, line);
            strcpy(candidate->phone, strtok(candidate->phone, ":"));
        } else if (strstr(line, "Email:")!= NULL) {
            strcpy(candidate->email, line);
            strcpy(candidate->email, strtok(candidate->email, ":"));
        } else if (strstr(line, "Education:")!= NULL) {
            strcpy(candidate->education, line);
            strcpy(candidate->education, strtok(candidate->education, ":"));
        } else if (strstr(line, "Experience:")!= NULL) {
            strcpy(candidate->experience, line);
            strcpy(candidate->experience, strtok(candidate->experience, ":"));
        }
    }
}

void display_candidate(Candidate *candidate) {
    printf("Name: %s\n", candidate->name);
    printf("Address: %s\n", candidate->address);
    printf("Phone: %s\n", candidate->phone);
    printf("Email: %s\n", candidate->email);
    printf("Education: %s\n", candidate->education);
    printf("Experience: %s\n", candidate->experience);
    printf("\n");
}

void main() {
    FILE *file;
    Candidate candidate;
    file = fopen("candidate_info.txt", "r");
    if (file == NULL) {
        printf("File not found\n");
        exit(0);
    }
    read_file(file, &candidate);
    display_candidate(&candidate);
    fclose(file);
}