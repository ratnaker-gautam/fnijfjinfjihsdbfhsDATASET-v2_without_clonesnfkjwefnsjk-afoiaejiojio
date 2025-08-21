//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_RESUMES 100

typedef struct {
    char name[50];
    char email[100];
    int phone;
    char address[200];
} Resume;

Resume resumes[MAX_RESUMES];
int num_resumes = 0;

void *parse_resume(void *arg) {
    char *line = (char *) arg;
    int i;

    for (i = 0; i < num_resumes; i++) {
        if (strcmp(line, resumes[i].name) == 0) {
            break;
        }
    }

    if (i == num_resumes) {
        num_resumes++;
        strcpy(resumes[num_resumes - 1].name, line);
    } else {
        strcat(resumes[i].address, "\n");
        strcat(resumes[i].address, line);
    }

    pthread_exit(0);
}

int main() {
    FILE *fp;
    char line[200];
    pthread_t threads[MAX_THREADS];
    int i, j;

    fp = fopen("resumes.txt", "r");

    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, 200, fp)!= NULL) {
        pthread_create(&threads[i], NULL, parse_resume, line);
        i++;
    }

    for (j = 0; j < i; j++) {
        pthread_join(threads[j], NULL);
    }

    for (i = 0; i < num_resumes; i++) {
        printf("Name: %s\nEmail: %s\nPhone: %d\nAddress: %s\n\n", resumes[i].name, resumes[i].email, resumes[i].phone, resumes[i].address);
    }

    fclose(fp);
    return 0;
}