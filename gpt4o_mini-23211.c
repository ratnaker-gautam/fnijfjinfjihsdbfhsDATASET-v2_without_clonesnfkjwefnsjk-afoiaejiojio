//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 200
#define MAX_CANDIDATES 100

typedef struct {
    char name[50];
    char email[50];
    char phone[15];
    char skills[5][30];
    int skill_count;
} Candidate;

void initialize_candidate(Candidate* candidate) {
    memset(candidate->name, 0, sizeof(candidate->name));
    memset(candidate->email, 0, sizeof(candidate->email));
    memset(candidate->phone, 0, sizeof(candidate->phone));
    candidate->skill_count = 0;
}

void parse_resume(const char* filepath, Candidate* candidate) {
    FILE* file = fopen(filepath, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filepath);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "Name:")) {
            sscanf(line, "Name: %[^\n]", candidate->name);
        }
        else if (strstr(line, "Email:")) {
            sscanf(line, "Email: %[^\n]", candidate->email);
        }
        else if (strstr(line, "Phone:")) {
            sscanf(line, "Phone: %[^\n]", candidate->phone);
        }
        else if (strstr(line, "Skills:")) {
            char* token = strtok(line + 7, ",");
            while (token != NULL && candidate->skill_count < 5) {
                strncpy(candidate->skills[candidate->skill_count], token, 29);
                candidate->skills[candidate->skill_count][29] = '\0'; // Ensure null-termination
                candidate->skill_count++;
                token = strtok(NULL, ",");
            }
        }
    }

    fclose(file);
}

void display_candidate_info(const Candidate* candidate) {
    printf("\n----- Candidate Information -----\n");
    printf("Name: %s\n", candidate->name);
    printf("Email: %s\n", candidate->email);
    printf("Phone: %s\n", candidate->phone);
    printf("Skills: ");
    for (int i = 0; i < candidate->skill_count; i++) {
        printf("%s%s", candidate->skills[i], (i < candidate->skill_count - 1) ? ", " : "\n");
    }
    printf("-----------------------------------\n");
}

void parse_multiple_resumes(const char* directory) {
    char filepath[100];
    Candidate candidates[MAX_CANDIDATES];
    int candidate_count = 0;

    for (int i = 1; i <= 10; i++) { // Looking for 10 resumes
        snprintf(filepath, sizeof(filepath), "%s/resume%d.txt", directory, i);
        if (candidate_count >= MAX_CANDIDATES) {
            printf("Maximum candidate limit reached.\n");
            break;
        }

        initialize_candidate(&candidates[candidate_count]);
        parse_resume(filepath, &candidates[candidate_count]);
        if (strlen(candidates[candidate_count].name) > 0) {
            candidate_count++;
        }
    }

    for (int i = 0; i < candidate_count; i++) {
        display_candidate_info(&candidates[i]);
    }
}

int main() {
    printf("Welcome to the Futuristic Resume Parsing System™\n");
    const char* resumes_directory = "./resumes"; // Change to your actual directory containing resumes.
    parse_multiple_resumes(resumes_directory);
    return 0;
}