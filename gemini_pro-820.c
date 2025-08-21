//GEMINI-pro DATASET v1.0 Category: Resume Parsing System ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum length of a resume string
#define MAX_RESUME_LENGTH 1000

// Define the maximum number of skills to search for
#define MAX_SKILLS 10

// Define the structure of a resume
typedef struct {
    char name[100];
    char email[100];
    char phone[100];
    char address[100];
    char skills[MAX_SKILLS][100];
    int num_skills;
} Resume;

// Parse a resume string into a Resume structure
Resume parse_resume(char *resume_string) {
    Resume resume;

    // Initialize the resume structure
    memset(&resume, 0, sizeof(Resume));

    // Parse the name
    char *name_start = strstr(resume_string, "Name:");
    if (name_start != NULL) {
        char *name_end = strchr(name_start, '\n');
        if (name_end != NULL) {
            strncpy(resume.name, name_start + 5, name_end - name_start - 5);
        }
    }

    // Parse the email
    char *email_start = strstr(resume_string, "Email:");
    if (email_start != NULL) {
        char *email_end = strchr(email_start, '\n');
        if (email_end != NULL) {
            strncpy(resume.email, email_start + 6, email_end - email_start - 6);
        }
    }

    // Parse the phone
    char *phone_start = strstr(resume_string, "Phone:");
    if (phone_start != NULL) {
        char *phone_end = strchr(phone_start, '\n');
        if (phone_end != NULL) {
            strncpy(resume.phone, phone_start + 6, phone_end - phone_start - 6);
        }
    }

    // Parse the address
    char *address_start = strstr(resume_string, "Address:");
    if (address_start != NULL) {
        char *address_end = strchr(address_start, '\n');
        if (address_end != NULL) {
            strncpy(resume.address, address_start + 8, address_end - address_start - 8);
        }
    }

    // Parse the skills
    char *skills_start = strstr(resume_string, "Skills:");
    if (skills_start != NULL) {
        char *skills_end = strchr(skills_start, '\n');
        if (skills_end != NULL) {
            char *skill_start = skills_start + 7;
            while (skill_start < skills_end) {
                char *skill_end = strchr(skill_start, ',');
                if (skill_end == NULL) {
                    skill_end = skills_end;
                }
                strncpy(resume.skills[resume.num_skills], skill_start, skill_end - skill_start);
                resume.num_skills++;
                skill_start = skill_end + 1;
            }
        }
    }

    // Return the resume structure
    return resume;
}

// Search a resume for a list of skills
int search_resume(Resume *resume, char **skills, int num_skills) {
    int found = 0;

    for (int i = 0; i < num_skills; i++) {
        for (int j = 0; j < resume->num_skills; j++) {
            if (strcmp(skills[i], resume->skills[j]) == 0) {
                found = 1;
                break;
            }
        }
    }

    return found;
}

// Print the resume
void print_resume(Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Address: %s\n", resume->address);
    printf("Skills: ");
    for (int i = 0; i < resume->num_skills; i++) {
        printf("%s, ", resume->skills[i]);
    }
    printf("\n");
}

// Main function
int main() {
    // Define the resume string
    char *resume_string = "Name: John Doe\nEmail: john.doe@example.com\nPhone: 555-123-4567\nAddress: 123 Main Street\nSkills: Java, Python, C++, JavaScript, HTML, CSS";

    // Parse the resume string
    Resume resume = parse_resume(resume_string);

    // Define the list of skills to search for
    char *skills[] = {"Java", "Python"};

    // Search the resume for the skills
    int found = search_resume(&resume, skills, 2);

    // Print the resume
    print_resume(&resume);

    return 0;
}