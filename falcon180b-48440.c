//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_SKILLS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    int num_skills;
    char skills[MAX_NUM_SKILLS][MAX_NAME_LENGTH];
} Resume;

Resume parse_resume(char* input) {
    Resume resume;
    char* line = strtok(input, "\n");
    char* token;
    int i = 0;

    while (line!= NULL) {
        if (i == 0) {
            strcpy(resume.name, line);
        } else if (i == 1) {
            strcpy(resume.address, line);
        } else if (i == 2) {
            strcpy(resume.phone, line);
        } else if (i == 3) {
            strcpy(resume.email, line);
        } else if (i >= 4) {
            token = strtok(line, ",");
            while (token!= NULL) {
                if (i < MAX_NUM_SKILLS) {
                    strcpy(resume.skills[i], token);
                    i++;
                }
                token = strtok(NULL, ",");
            }
        }
        line = strtok(NULL, "\n");
        i++;
    }

    resume.num_skills = i;

    return resume;
}

void print_resume(Resume resume) {
    printf("Name: %s\n", resume.name);
    printf("Address: %s\n", resume.address);
    printf("Phone: %s\n", resume.phone);
    printf("Email: %s\n", resume.email);
    printf("Skills:\n");
    for (int i = 0; i < resume.num_skills; i++) {
        printf("%s\n", resume.skills[i]);
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter resume in the following format:\nName\nAddress\nPhone\nEmail\nSkill1,Skill2,Skill3...\n");
    fgets(input, MAX_LINE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    Resume resume = parse_resume(input);
    print_resume(resume);

    return 0;
}