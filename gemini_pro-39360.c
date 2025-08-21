//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: excited
// Brace yourself, for the C Resume Parsing System that'll make your day!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants to spice things up
#define MAX_CANDIDATES 100
#define MAX_SKILLS 10

// Our super-cool candidate struct
typedef struct Candidate {
    char name[50];
    int age;
    char skills[MAX_SKILLS][50];
    int num_skills;
} Candidate;

// Function prototypes that'll do the magic
void parse_resume(Candidate *candidates, int *num_candidates);
void print_candidates(Candidate *candidates, int num_candidates);

int main() {
    // Prepare for takeoff - let's parse some resumes!
    Candidate candidates[MAX_CANDIDATES];
    int num_candidates = 0;
    parse_resume(candidates, &num_candidates);

    // Time to show off the stellar candidates we've found!
    printf("\n**Behold, the Resume Parsing System strikes again!**\n");
    print_candidates(candidates, num_candidates);

    return 0;
}

// Parsing resumes like a boss!
void parse_resume(Candidate *candidates, int *num_candidates) {
    // Open the resume file with a dash of style
    FILE *resume_file = fopen("resumes.txt", "r");
    if (resume_file == NULL) {
        printf("Oops, something went wrong opening the resume file. Abort mission!\n");
        return;
    }

    // Time to sort through all the amazing resumes
    char line[200];
    while (fgets(line, sizeof(line), resume_file)) {
        Candidate candidate;

        // Get the name - the star of the show
        sscanf(line, "%s", candidate.name);

        // Age - how experienced they are
        sscanf(line, "%*s %d", &candidate.age);

        // Skills - their superpowers
        int i = 0;
        while (sscanf(line, "%*s %s", candidate.skills[i]) != EOF) {
            candidate.num_skills++;
            i++;
            if (candidate.num_skills >= MAX_SKILLS) break;
        }

        // Add this star candidate to our collection
        candidates[*num_candidates] = candidate;
        (*num_candidates)++;
    }

    // We're done parsing the resumes - mission accomplished!
    fclose(resume_file);
}

// Showcasing the best of the best
void print_candidates(Candidate *candidates, int num_candidates) {
    printf("\n**Drumroll, please! Presenting our top candidates:**\n");

    // Loop through each candidate and flaunt their details
    for (int i = 0; i < num_candidates; i++) {
        printf("\n**Candidate %d: %s**\n", i + 1, candidates[i].name);
        printf("Age: %d\n", candidates[i].age);

        // Highlight their skills - the secret to their awesomeness
        printf("Skills:\n");
        for (int j = 0; j < candidates[i].num_skills; j++) {
            printf("- %s\n", candidates[i].skills[j]);
        }
    }
}