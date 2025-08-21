//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char education[100];
    char experience[200];
} Candidate;

void extract_name(char *line, Candidate *candidate) {
    int i = 0;
    while (isspace(line[i])) i++;
    int j = 0;
    for (; line[i] && line[i] != ',' && j < 50; i++, j++) {
        candidate->name[j] = line[i];
    }
    candidate->name[j] = '\0';
}

void extract_education(char *line, Candidate *candidate) {
    int i = 0;
    while (isspace(line[i])) i++;
    int start = i;
    while (line[i] && line[i] != ',' && line[i] != '\n') i++;
    int len = i - start;
    memcpy(candidate->education, &line[start], len);
    candidate->education[len] = '\0';
}

void extract_experience(char *line, Candidate *candidate) {
    int i = 0;
    while (isspace(line[i])) i++;
    int start = i;
    while (line[i] && line[i] != '\n') i++;
    int len = i - start;
    memcpy(candidate->experience, &line[start], len);
    candidate->experience[len] = '\0';
}

int main() {
    FILE *resume = fopen("resume.txt", "r");
    if (!resume) {
        perror("Error opening resume file");
        return 1;
    }

    Candidate candidate;
    char line[200];
    while (fgets(line, sizeof(line), resume)) {
        if (strstr(line, "Name:") || strstr(line, "name:")) {
            extract_name(line, &candidate);
            printf("Name: %s\n", candidate.name);
        } else if (strstr(line, "Education:") || strstr(line, "education:")) {
            extract_education(line, &candidate);
            printf("Education: %s\n", candidate.education);
        } else if (strstr(line, "Experience:") || strstr(line, "experience:")) {
            extract_experience(line, &candidate);
            printf("Experience: %s\n", candidate.experience);
        }
    }

    fclose(resume);
    return 0;
}