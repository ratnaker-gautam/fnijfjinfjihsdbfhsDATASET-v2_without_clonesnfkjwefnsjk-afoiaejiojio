//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_CANDIDATES 100
#define MAX_NAME_LENGTH 50
#define MAX_SKILLS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int experience;
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
} Candidate;

// Function declarations
void parseResume(FILE *file, Candidate *candidate);
void displayCandidate(Candidate candidate);
void parseSkills(char *skills_line, Candidate *candidate);
int isEndOfResume(char *line);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }
    
    Candidate candidates[MAX_CANDIDATES];
    int candidate_count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (!isEndOfResume(line)) {
            if (candidate_count < MAX_CANDIDATES) {
                parseResume(file, &candidates[candidate_count]);
                candidate_count++;
            }
        } else {
            break;
        }
    }

    fclose(file);

    for (int i = 0; i < candidate_count; i++) {
        displayCandidate(candidates[i]);
    }

    return 0;
}

void parseResume(FILE *file, Candidate *candidate) {
    char line[MAX_LINE_LENGTH];
    
    // Parse Name
    fgets(candidate->name, sizeof(candidate->name), file);
    candidate->name[strcspn(candidate->name, "\n")] = 0; // Remove newline

    // Parse Experience
    fgets(line, sizeof(line), file);
    candidate->experience = atoi(line);

    // Parse Skills
    fgets(line, sizeof(line), file);
    parseSkills(line, candidate);
}

void parseSkills(char *skills_line, Candidate *candidate) {
    char *token = strtok(skills_line, ",");
    candidate->skill_count = 0;

    while (token != NULL && candidate->skill_count < MAX_SKILLS) {
        strcpy(candidate->skills[candidate->skill_count], token);
        candidate->skills[candidate->skill_count][strcspn(candidate->skills[candidate->skill_count], "\n")] = 0; // Remove newline
        candidate->skill_count++;
        token = strtok(NULL, ",");
    }
}

int isEndOfResume(char *line) {
    return strcmp(line, "---\n") == 0; // End indicator for resumes
}

void displayCandidate(Candidate candidate) {
    printf("Candidate Name: %s\n", candidate.name);
    printf("Experience: %d years\n", candidate.experience);
    printf("Skills: ");
    for (int i = 0; i < candidate.skill_count; i++) {
        printf("%s", candidate.skills[i]);
        if (i < candidate.skill_count - 1) printf(", ");
    }
    printf("\n\n");
}