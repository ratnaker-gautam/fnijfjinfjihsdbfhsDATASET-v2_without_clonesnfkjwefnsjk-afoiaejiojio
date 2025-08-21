//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_CANDIDATES 100
#define MAX_SKILLS 10

typedef struct candidate {
    char name[50];
    char email[50];
    char phone[20];
    char skills[MAX_SKILLS][50];
    int num_skills;
} candidate_t;

candidate_t candidates[MAX_CANDIDATES];
int num_candidates = 0;

void parse_resume(FILE *fp) {
    char line[100];
    char *token;

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Name:", 5) == 0) {
            token = strtok(line, ":");
            strcpy(candidates[num_candidates].name, strtok(NULL, ":"));
        } else if (strncmp(line, "Email:", 6) == 0) {
            token = strtok(line, ":");
            strcpy(candidates[num_candidates].email, strtok(NULL, ":"));
        } else if (strncmp(line, "Phone:", 6) == 0) {
            token = strtok(line, ":");
            strcpy(candidates[num_candidates].phone, strtok(NULL, ":"));
        } else if (strncmp(line, "Skills:", 7) == 0) {
            token = strtok(line, ":");
            while ((token = strtok(NULL, ", ")) != NULL) {
                strcpy(candidates[num_candidates].skills[candidates[num_candidates].num_skills++], token);
            }
        }
    }
}

void print_candidates() {
    for (int i = 0; i < num_candidates; i++) {
        printf("Candidate %d:\n", i + 1);
        printf("Name: %s\n", candidates[i].name);
        printf("Email: %s\n", candidates[i].email);
        printf("Phone: %s\n", candidates[i].phone);
        printf("Skills:\n");
        for (int j = 0; j < candidates[i].num_skills; j++) {
            printf("  - %s\n", candidates[i].skills[j]);
        }
        printf("\n");
    }
}

int main() {
    FILE *fp;

    fp = fopen("resumes.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    parse_resume(fp);

    print_candidates();

    fclose(fp);

    return 0;
}