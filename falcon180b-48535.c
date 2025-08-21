//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_RESUMES 100
#define MAX_NAME_LENGTH 50
#define MAX_EDUCATION_LENGTH 100
#define MAX_EXPERIENCE_LENGTH 200
#define MAX_SKILL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char education[MAX_EDUCATION_LENGTH];
    char experience[MAX_EXPERIENCE_LENGTH];
    char skills[MAX_SKILL_LENGTH];
} Resume;

Resume resumes[MAX_RESUMES];
int num_resumes = 0;

void *parse_resume(void *arg) {
    int i;
    char line[100];
    Resume *resume = (Resume *) arg;

    for (i = 0; i < 4; i++) {
        fgets(line, sizeof(line), stdin);
        if (i == 0) {
            strcpy(resume->name, line);
        } else if (i == 1) {
            strcpy(resume->education, line);
        } else if (i == 2) {
            strcpy(resume->experience, line);
        } else if (i == 3) {
            strcpy(resume->skills, line);
        }
    }

    pthread_exit(0);
}

int main() {
    int i, j;
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_RESUMES; i++) {
        resumes[i].name[0] = '\0';
        resumes[i].education[0] = '\0';
        resumes[i].experience[0] = '\0';
        resumes[i].skills[0] = '\0';
    }

    num_resumes = 0;

    while (num_resumes < MAX_RESUMES) {
        printf("Enter resume (or 'done' to finish):\n");
        fgets(resumes[num_resumes].name, sizeof(resumes[num_resumes].name), stdin);

        if (strcmp(resumes[num_resumes].name, "done") == 0) {
            break;
        }

        num_resumes++;
    }

    for (i = 0; i < num_resumes; i++) {
        for (j = 0; j < MAX_THREADS; j++) {
            if (pthread_create(&threads[j], NULL, parse_resume, &resumes[i])!= 0) {
                printf("Error creating thread\n");
                exit(1);
            }
        }

        for (j = 0; j < MAX_THREADS; j++) {
            pthread_join(threads[j], NULL);
        }
    }

    return 0;
}