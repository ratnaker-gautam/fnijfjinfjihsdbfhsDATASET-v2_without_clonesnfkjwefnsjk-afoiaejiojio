//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_PHONE_LENGTH 20
#define MAX_SKILLS 5
#define MAX_EXPERIENCE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_LINE_LENGTH];
    int skill_count;
    char experience[MAX_EXPERIENCE_LENGTH];
} Resume;

void parse_line(char *line, Resume *resume, int line_number) {
    if (line_number == 0) {
        strncpy(resume->name, line, MAX_NAME_LENGTH);
    } else if (line_number == 1) {
        strncpy(resume->email, line, MAX_EMAIL_LENGTH);
    } else if (line_number == 2) {
        strncpy(resume->phone, line, MAX_PHONE_LENGTH);
    } else if (line_number >= 3 && line_number < 3 + MAX_SKILLS) {
        if (resume->skill_count < MAX_SKILLS) {
            strncpy(resume->skills[resume->skill_count], line, MAX_LINE_LENGTH);
            resume->skill_count++;
        }
    } else if (line_number == 3 + MAX_SKILLS) {
        strncpy(resume->experience, line, MAX_EXPERIENCE_LENGTH);
    }
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        printf("%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            printf(", ");
        }
    }
    printf("\nExperience: %s\n", resume->experience);
}

void save_resume_to_file(const Resume *resume, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Could not open file for writing");
        return;
    }
    
    fprintf(file, "Name: %s\n", resume->name);
    fprintf(file, "Email: %s\n", resume->email);
    fprintf(file, "Phone: %s\n", resume->phone);
    fprintf(file, "Skills: ");
    for (int i = 0; i < resume->skill_count; i++) {
        fprintf(file, "%s", resume->skills[i]);
        if (i < resume->skill_count - 1) {
            fprintf(file, ", ");
        }
    }
    fprintf(file, "\nExperience: %s\n", resume->experience);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume_file>\n", argv[0]);
        return 1;
    }

    FILE *resume_file = fopen(argv[1], "r");
    if (resume_file == NULL) {
        perror("Could not open resume file");
        return 1;
    }

    Resume resumes[MAX_RESUMES];
    int resume_count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), resume_file) && resume_count < MAX_RESUMES) {
        Resume resume = {0};
        int line_number = 0;

        do {
            // Remove newline character
            line[strcspn(line, "\n")] = 0;

            parse_line(line, &resume, line_number);
            line_number++;
        } while (fgets(line, sizeof(line), resume_file) && line_number <= 3 + MAX_SKILLS);

        // We parse the experience after exiting the skill loop
        if (line_number > 3 + MAX_SKILLS) {
            line[strcspn(line, "\n")] = 0; // Get experience line
            strncpy(resume.experience, line, MAX_EXPERIENCE_LENGTH);
        }

        resumes[resume_count] = resume;
        resume_count++;
    }

    fclose(resume_file);
    
    // Print all resumes
    for (int i = 0; i < resume_count; i++) {
        printf("\n--- Resume %d ---\n", i + 1);
        print_resume(&resumes[i]);
    }

    // Save to a new file
    for (int i = 0; i < resume_count; i++) {
        char filename[100];
        snprintf(filename, sizeof(filename), "resume_%d.txt", i + 1);
        save_resume_to_file(&resumes[i], filename);
    }

    return 0;
}