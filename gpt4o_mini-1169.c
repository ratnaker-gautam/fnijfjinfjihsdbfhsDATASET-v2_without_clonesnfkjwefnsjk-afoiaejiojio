//GPT-4o-mini DATASET v1.0 Category: Resume Parsing System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_RESUMES 100
#define LINE_LENGTH 256
#define MAX_SKILLS 10

typedef struct {
    char name[50];
    char email[50];
    char skills[MAX_SKILLS][30];
    int skill_count;
} Resume;

Resume resumes[MAX_RESUMES];
int resume_count = 0;
pthread_mutex_t mutex;

void *parse_resume(void *filename) {
    FILE *file = fopen((char *)filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", (char *)filename);
        return NULL;
    }

    Resume temp_resume;
    temp_resume.skill_count = 0;
    char line[LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line + 5, "%[^\n]", temp_resume.name);
        } else if (strncmp(line, "Email:", 6) == 0) {
            sscanf(line + 6, "%[^\n]", temp_resume.email);
        } else if (strncmp(line, "Skill:", 6) == 0) {
            if (temp_resume.skill_count < MAX_SKILLS) {
                sscanf(line + 6, "%[^\n]", temp_resume.skills[temp_resume.skill_count]);
                temp_resume.skill_count++;
            }
        }
    }

    fclose(file);

    pthread_mutex_lock(&mutex);
    resumes[resume_count++] = temp_resume;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void print_resumes() {
    printf("\nParsed Resumes:\n");
    for (int i = 0; i < resume_count; i++) {
        printf("Resume #%d:\n", i + 1);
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

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <resume1.txt> <resume2.txt> ... <resumeN.txt>\n", argv[0]);
        return 1;
    }

    pthread_mutex_init(&mutex, NULL);
    pthread_t threads[MAX_RESUMES];
    int thread_count = 0;

    for (int i = 1; i < argc; i++) {
        if (thread_count < MAX_RESUMES) {
            pthread_create(&threads[thread_count++], NULL, parse_resume, argv[i]);
        }
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    print_resumes();

    pthread_mutex_destroy(&mutex);
    return 0;
}