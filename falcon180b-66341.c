//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char first_name[MAX_WORD_LENGTH];
    char last_name[MAX_WORD_LENGTH];
    char email[MAX_WORD_LENGTH];
    char phone[MAX_WORD_LENGTH];
    char address[MAX_LINE_LENGTH];
} Resume;

void parse_line(char *line, Resume *resume);

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    Resume resume;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        parse_line(line, &resume);
    }

    fclose(fp);

    printf("First name: %s\n", resume.first_name);
    printf("Last name: %s\n", resume.last_name);
    printf("Email: %s\n", resume.email);
    printf("Phone: %s\n", resume.phone);
    printf("Address: %s\n", resume.address);

    return 0;
}

void parse_line(char *line, Resume *resume) {
    char *token;
    int i = 0;

    token = strtok(line, ",");
    while (token!= NULL) {
        switch (i) {
            case 0:
                strcpy(resume->first_name, token);
                break;
            case 1:
                strcpy(resume->last_name, token);
                break;
            case 2:
                strcpy(resume->email, token);
                break;
            case 3:
                strcpy(resume->phone, token);
                break;
            case 4:
                strcpy(resume->address, token);
                break;
            default:
                break;
        }
        token = strtok(NULL, ",");
        i++;
    }
}