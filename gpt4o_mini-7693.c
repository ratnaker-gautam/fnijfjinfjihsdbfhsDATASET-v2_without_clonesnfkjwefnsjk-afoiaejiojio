//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_SKILLS 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILLS][MAX_NAME_LENGTH];
    int skill_count;
} Resume;

void parse_resume(const char *filename, Resume *resume) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int state = 0; // 0 - name, 1 - email, 2 - phone, 3 - skills

    while (fgets(line, sizeof(line), file)) {
        // Remove newline character if exists
        line[strcspn(line, "\n")] = '\0';

        switch(state) {
            case 0:
                strcpy(resume->name, line);
                state++;
                break;
            case 1:
                strcpy(resume->email, line);
                state++;
                break;
            case 2:
                strcpy(resume->phone, line);
                state++;
                break;
            case 3:
                if (resume->skill_count < MAX_SKILLS) {
                    strcpy(resume->skills[resume->skill_count], line);
                    resume->skill_count++;
                }
                break;
            default:
                break;
        }
    }

    fclose(file);
}

void display_resume(const Resume *resume) {
    printf("====================================\n");
    printf("          Resume Details            \n");
    printf("====================================\n");
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    printf("====================================\n");
}

int main() {
    Resume my_resume;
    my_resume.skill_count = 0;

    const char *filename = "resume.txt"; // Input resume file

    // Assuming the resume.txt follows this format:
    // Name
    // Email
    // Phone Number
    // Skill 1
    // Skill 2
    // ...
    
    parse_resume(filename, &my_resume);
    display_resume(&my_resume);

    return 0;
}