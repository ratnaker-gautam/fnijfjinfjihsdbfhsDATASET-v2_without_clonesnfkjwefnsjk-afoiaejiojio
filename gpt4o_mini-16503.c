//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUME_LEN 1024
#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100
#define MAX_PHONE_LEN 15
#define MAX_SKILLS 10

// Structure to hold a parsed resume, in this funny universe
typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    char skills[MAX_SKILLS][MAX_NAME_LEN];
    int skill_count;
} Resume;

// Function to parse a resume string. Warning: Expectations may vary.
Resume parse_resume(const char *resume_str) {
    Resume parsed_resume;
    memset(&parsed_resume, 0, sizeof(Resume)); // Clear the structure before use
    char *token;

    // Let's start with some name-tastic fun
    token = strtok(resume_str, "\n");
    if (token != NULL) {
        strncpy(parsed_resume.name, token, MAX_NAME_LEN);
        printf("Parsed Name: %s\n", parsed_resume.name);
    }

    // Email parsing, because who doesn't love emails?
    token = strtok(NULL, "\n");
    if (token != NULL) {
        strncpy(parsed_resume.email, token, MAX_EMAIL_LEN);
        printf("Parsed Email: %s\n", parsed_resume.email);
    }

    // Phone numbers: The more digits the better, right?
    token = strtok(NULL, "\n");
    if (token != NULL) {
        strncpy(parsed_resume.phone, token, MAX_PHONE_LEN);
        printf("Parsed Phone: %s\n", parsed_resume.phone);
    }

    // Now gather all those fabulous skills!
    while ((token = strtok(NULL, ",")) != NULL) {
        if (parsed_resume.skill_count < MAX_SKILLS) {
            strncpy(parsed_resume.skills[parsed_resume.skill_count], token, MAX_NAME_LEN);
            parsed_resume.skill_count++;
        } else {
            printf("Too many skills! You've been officially named 'Skillzilla'.\n");
            break;
        }
    }

    // Print out the collected skills (the more ridiculous, the better!)
    printf("You've got skills like:\n");
    for (int i = 0; i < parsed_resume.skill_count; i++) {
        printf("Skill #%d: %s", i + 1, parsed_resume.skills[i]);
        if (strstr(parsed_resume.skills[i], "Ninja")) {
            printf(" 🥷 (Watch out, hiring managers!)");
        }
        printf("\n");
    }

    return parsed_resume;
}

int main() {
    // Sample resume, jam-packed with *ahem* character!
    const char *resume_example =
        "John Doe\n"
        "john.doe@example.com\n"
        "(123) 456-7890\n"
        "C programming, Ninja skills, Extreme sleeping, Coffee enthusiast, Cat whisperer, Web Surfing, Procrastination, Analyzing memes, Overthinking";

    printf("Welcome to the Resume Parsing Extravaganza!\n\n");
    printf("Let's see what lives in this glorious resume!\n");

    Resume resume = parse_resume(resume_example);

    printf("\nParsing Complete! Remember, whether you get hired or not, you have skills!\n");
    
    return 0;
}