//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100
#define MAX_SKILLS 10
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char skills[MAX_SKILLS][MAX_SKILL_LENGTH];
    int skill_count;
} Resume;

int load_resumes(const char *filename, Resume resumes[], int max_resumes);
void print_resumes(const Resume resumes[], int count);
void search_by_skill(const Resume resumes[], int count, const char *skill);

int main() {
    Resume resumes[MAX_RESUMES];
    int count = load_resumes("resumes.txt", resumes, MAX_RESUMES);
    
    if (count < 0) {
        fprintf(stderr, "Error loading resumes from file.\n");
        return EXIT_FAILURE;
    }
    
    printf("Loaded %d resumes:\n", count);
    print_resumes(resumes, count);
    
    char skill_to_search[MAX_SKILL_LENGTH];
    printf("Enter a skill to search for: ");
    scanf("%s", skill_to_search);
    
    printf("Resumes with skill '%s':\n", skill_to_search);
    search_by_skill(resumes, count, skill_to_search);
    
    return EXIT_SUCCESS;
}

int load_resumes(const char *filename, Resume resumes[], int max_resumes) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1; // Could not open file
    }
    
    int count = 0;
    while (count < max_resumes && !feof(file)) {
        fscanf(file, " %99[^\n]", resumes[count].name);
        fscanf(file, " %99[^\n]", resumes[count].email);
        
        resumes[count].skill_count = 0;
        char skill[MAX_SKILL_LENGTH];
        while (fscanf(file, " %49[^\n]", skill) == 1) {
            if (resumes[count].skill_count < MAX_SKILLS) {
                strcpy(resumes[count].skills[resumes[count].skill_count], skill);
                resumes[count].skill_count++;
            }
        }
        
        count++;
        fgetc(file); // To consume the newline after skills
    }
    
    fclose(file);
    return count;
}

void print_resumes(const Resume resumes[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Resume %d:\n", i + 1);
        printf("Name: %s\n", resumes[i].name);
        printf("Email: %s\n", resumes[i].email);
        printf("Skills: ");
        for (int j = 0; j < resumes[i].skill_count; j++) {
            printf("%s", resumes[i].skills[j]);
            if (j < resumes[i].skill_count - 1) {
                printf(", ");
            }
        }
        printf("\n\n");
    }
}

void search_by_skill(const Resume resumes[], int count, const char *skill) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < resumes[i].skill_count; j++) {
            if (strcmp(resumes[i].skills[j], skill) == 0) {
                printf("Name: %s, Email: %s\n", resumes[i].name, resumes[i].email);
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        printf("No resumes found with skill '%s'.\n", skill);
    }
}