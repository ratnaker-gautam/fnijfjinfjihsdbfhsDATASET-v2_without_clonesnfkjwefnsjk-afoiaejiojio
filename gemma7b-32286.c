//Gemma-7B DATASET v1.0 Category: Resume Parsing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ resumes 10

typedef struct resume {
    char *name;
    char *email;
    char *phone;
    char *summary;
    struct resume *next;
} resume;

resume *parse_resumes(char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    resume *head = NULL;
    resume *tail = NULL;

    char line[256];
    while (fgets(line, 256, fp) != NULL) {
        char *name = strchr(line, ' ');
        char *email = strchr(line, '@');
        char *phone = strchr(line, '-');
        char *summary = strchr(line, '.');

        if (name && email && phone && summary) {
            resume *new_resume = malloc(sizeof(resume));
            new_resume->name = strdup(name);
            new_resume->email = strdup(email);
            new_resume->phone = strdup(phone);
            new_resume->summary = strdup(summary);
            new_resume->next = NULL;

            if (head == NULL) {
                head = new_resume;
            } else {
                tail->next = new_resume;
            }
            tail = new_resume;
        }
    }

    fclose(fp);
    return head;
}

int main()
{
    resume *head = parse_resumes("resumes.txt");

    while (head) {
        printf("Name: %s\n", head->name);
        printf("Email: %s\n", head->email);
        printf("Phone: %s\n", head->phone);
        printf("Summary: %s\n", head->summary);
        printf("\n");
        head = head->next;
    }

    return 0;
}