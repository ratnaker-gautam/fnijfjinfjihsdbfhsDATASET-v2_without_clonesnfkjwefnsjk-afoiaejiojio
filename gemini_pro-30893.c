//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a resume string
#define MAX_RESUME_LEN 1024

// Define the maximum number of skills to store per resume
#define MAX_SKILLS 10

// Define the maximum length of a skill string
#define MAX_SKILL_LEN 32

// Define the structure of a skill
typedef struct Skill {
    char name[MAX_SKILL_LEN];
    int level;
} Skill;

// Define the structure of a resume
typedef struct Resume {
    char name[MAX_RESUME_LEN];
    char email[MAX_RESUME_LEN];
    char phone[MAX_RESUME_LEN];
    char address[MAX_RESUME_LEN];
    char summary[MAX_RESUME_LEN];
    Skill skills[MAX_SKILLS];
    int num_skills;
} Resume;

// Function to parse a resume string and store the data in a Resume struct
int parse_resume(char *resume_str, Resume *resume) {
    // Initialize the resume struct
    memset(resume, 0, sizeof(Resume));

    // Parse the name
    char *name_start = strstr(resume_str, "Name: ");
    if (name_start == NULL) {
        return -1;
    }
    char *name_end = strchr(name_start, '\n');
    if (name_end == NULL) {
        return -1;
    }
    strncpy(resume->name, name_start + 6, name_end - name_start - 6);

    // Parse the email
    char *email_start = strstr(resume_str, "Email: ");
    if (email_start == NULL) {
        return -1;
    }
    char *email_end = strchr(email_start, '\n');
    if (email_end == NULL) {
        return -1;
    }
    strncpy(resume->email, email_start + 7, email_end - email_start - 7);

    // Parse the phone
    char *phone_start = strstr(resume_str, "Phone: ");
    if (phone_start == NULL) {
        return -1;
    }
    char *phone_end = strchr(phone_start, '\n');
    if (phone_end == NULL) {
        return -1;
    }
    strncpy(resume->phone, phone_start + 7, phone_end - phone_start - 7);

    // Parse the address
    char *address_start = strstr(resume_str, "Address: ");
    if (address_start == NULL) {
        return -1;
    }
    char *address_end = strchr(address_start, '\n');
    if (address_end == NULL) {
        return -1;
    }
    strncpy(resume->address, address_start + 9, address_end - address_start - 9);

    // Parse the summary
    char *summary_start = strstr(resume_str, "Summary: ");
    if (summary_start == NULL) {
        return -1;
    }
    char *summary_end = strstr(summary_start, "\n\n");
    if (summary_end == NULL) {
        return -1;
    }
    strncpy(resume->summary, summary_start + 9, summary_end - summary_start - 9);

    // Parse the skills
    char *skills_start = strstr(resume_str, "Skills: ");
    if (skills_start == NULL) {
        return -1;
    }
    char *skills_end = strstr(skills_start, "\n\n");
    if (skills_end == NULL) {
        return -1;
    }

    char *skill_start = skills_start + 8;
    while (skill_start < skills_end) {
        char *skill_end = strchr(skill_start, '\n');
        if (skill_end == NULL) {
            break;
        }

        Skill skill;
        strncpy(skill.name, skill_start, skill_end - skill_start);
        skill.level = 0;

        // Parse the skill level
        char *level_start = strstr(skill_start, "(");
        if (level_start != NULL) {
            char *level_end = strchr(level_start, ')');
            if (level_end != NULL) {
                char level_str[4];
                strncpy(level_str, level_start + 1, level_end - level_start - 1);
                skill.level = atoi(level_str);
            }
        }

        resume->skills[resume->num_skills++] = skill;

        skill_start = skill_end + 1;
    }

    return 0;
}

// Function to print the data from a Resume struct
void print_resume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Summary: %s\n", resume->summary);
    printf("Skills:\n");
    for (int i = 0; i < resume->num_skills; i++) {
        printf(" - %s (%d)\n", resume->skills[i].name, resume->skills[i].level);
    }
}

int main() {
    // Read the resume from a file
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char resume_str[MAX_RESUME_LEN];
    fread(resume_str, 1, MAX_RESUME_LEN, file);
    fclose(file);

    // Parse the resume
    Resume resume;
    if (parse_resume(resume_str, &resume) != 0) {
        perror("Error parsing resume");
        return EXIT_FAILURE;
    }

    // Print the resume
    print_resume(&resume);

    return EXIT_SUCCESS;
}