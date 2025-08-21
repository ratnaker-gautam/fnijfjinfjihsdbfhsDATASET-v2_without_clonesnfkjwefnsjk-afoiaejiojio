//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024

typedef struct {
    char name[64];
    char position[64];
    char company[128];
    char date[32];
} Resume;

Resume parse_resume(char *line) {
    Resume r = {0};
    char *token = strtok(line, ",");
    int i = 0;

    while (token!= NULL && i < 4) {
        switch (i) {
            case 0:
                strncpy(r.name, token, sizeof(r.name));
                break;
            case 1:
                strncpy(r.position, token, sizeof(r.position));
                break;
            case 2:
                strncpy(r.company, token, sizeof(r.company));
                break;
            case 3:
                strncpy(r.date, token, sizeof(r.date));
                break;
            default:
                break;
        }
        token = strtok(NULL, ",");
        i++;
    }

    return r;
}

void print_resume(Resume r) {
    printf("Name: %s\n", r.name);
    printf("Position: %s\n", r.position);
    printf("Company: %s\n", r.company);
    printf("Date: %s\n", r.date);
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    Resume r;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        r = parse_resume(line);
        print_resume(r);
    }

    fclose(fp);
    return 0;
}