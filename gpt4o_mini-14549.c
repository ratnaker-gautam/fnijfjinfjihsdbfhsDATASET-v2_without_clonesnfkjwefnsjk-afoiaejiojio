//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 50
#define MAX_SKILL_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 200
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char skills[MAX_SKILL_LENGTH][MAX_SKILL_LENGTH];
    int skill_count;
    char experiences[MAX_EXPERIENCE_LENGTH][MAX_EXPERIENCE_LENGTH];
    int experience_count;
} Resume;

int read_resumes(const char *filename, Resume resumes[], int max_resumes) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return -1;
    }

    int count = 0;
    while (count < max_resumes && !feof(file)) {
        Resume r;
        memset(&r, 0, sizeof(Resume));
        
        fscanf(file, "Name: %[^\n]\n", r.name);
        fscanf(file, "Email: %[^\n]\n", r.email);
        fscanf(file, "Phone: %[^\n]\n", r.phone);
        
        fscanf(file, "Skills: ");
        char skill[MAX_SKILL_LENGTH];
        while (fscanf(file, "%[^\n]\n", skill) == 1 && strcmp(skill, "End Skills") != 0) {
            strcpy(r.skills[r.skill_count++], skill);
        }

        fscanf(file, "Experiences: ");
        char experience[MAX_EXPERIENCE_LENGTH];
        while (fscanf(file, "%[^\n]\n", experience) == 1 && strcmp(experience, "End Experiences") != 0) {
            strcpy(r.experiences[r.experience_count++], experience);
        }

        resumes[count++] = r;
    }

    fclose(file);
    return count;
}

void print_resume(const Resume *resume) {
    printf("Name: %s\n", resume->name);
    printf("Email: %s\n", resume->email);
    printf("Phone: %s\n", resume->phone);
    printf("Skills:\n");
    for (int i = 0; i < resume->skill_count; i++) {
        printf(" - %s\n", resume->skills[i]);
    }
    
    printf("Experiences:\n");
    for (int i = 0; i < resume->experience_count; i++) {
        printf(" - %s\n", resume->experiences[i]);
    }
    printf("\n");
}

void sort_resumes_by_name(Resume resumes[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(resumes[i].name, resumes[j].name) > 0) {
                Resume temp = resumes[i];
                resumes[i] = resumes[j];
                resumes[j] = temp;
            }
        }
    }
}

int main() {
    Resume resumes[MAX_RESUMES];
    int resume_count = read_resumes("resumes.txt", resumes, MAX_RESUMES);
    if (resume_count < 0) {
        return EXIT_FAILURE;
    }

    sort_resumes_by_name(resumes, resume_count);

    printf("Parsed Resumes:\n\n");
    for (int i = 0; i < resume_count; i++) {
        print_resume(&resumes[i]);
    }

    return EXIT_SUCCESS;
}