//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SKILLS 10
#define MAX_NAME_LENGTH 50

// Structure to hold a candidate's information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skills_count;
} Candidate;

// Function to initialize a candidate
void init_candidate(Candidate *candidate) {
    strcpy(candidate->name, "Unknown");
    strcpy(candidate->email, "None");
    strcpy(candidate->phone, "None");
    candidate->skills_count = 0;
}

// Function to print candidate details with a romantic flair
void display_candidate(const Candidate *candidate) {
    printf("\n~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~\n");
    printf("A Dreamer in the Realm of Code:\n\n");
    printf("Name: %s\n", candidate->name);
    printf("Email: %s\n", candidate->email);
    printf("Phone: %s\n", candidate->phone);
    printf("Skills that make hearts flutter:\n");
    
    for (int i = 0; i < candidate->skills_count; i++) {
        printf("  - %s\n", candidate->skills[i]);
    }
    
    printf("May your skills lead you to a new romance with the world of technology!\n");
    printf("~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~\n");
}

// Function to parse a resume line for skills
void parse_skills(Candidate *candidate, char *line) {
    char *token = strtok(line, ",");
    while (token != NULL && candidate->skills_count < MAX_SKILLS) {
        strcpy(candidate->skills[candidate->skills_count], token);
        candidate->skills_count++;
        token = strtok(NULL, ",");
    }
}

// Function to read a resume file and fill the candidate's information
void parse_resume(const char *filename, Candidate *candidate) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Trim newline character from end of line
        line[strcspn(line, "\n")] = 0;
        
        // Romance is in the details; let's parse
        if (strstr(line, "Name:") != NULL) {
            sscanf(line, "Name: %[^\n]", candidate->name);
        } else if (strstr(line, "Email:") != NULL) {
            sscanf(line, "Email: %[^\n]", candidate->email);
        } else if (strstr(line, "Phone:") != NULL) {
            sscanf(line, "Phone: %[^\n]", candidate->phone);
        } else if (strstr(line, "Skills:") != NULL) {
            char *skills_str = line + strlen("Skills: ");
            parse_skills(candidate, skills_str);
        }
    }
    
    fclose(file);
}

int main() {
    Candidate candidate;
    init_candidate(&candidate);

    const char *filename = "resume.txt";
    parse_resume(filename, &candidate);

    display_candidate(&candidate);

    return 0;
}