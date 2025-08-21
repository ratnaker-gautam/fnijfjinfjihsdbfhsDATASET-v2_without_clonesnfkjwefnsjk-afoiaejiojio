//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_FIELD_LENGTH 80
#define MAX_NUM_FIELDS 20

typedef struct {
    char field[MAX_FIELD_LENGTH];
    int length;
} field_t;

typedef struct {
    field_t fields[MAX_NUM_FIELDS];
    int num_fields;
} resume_t;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *delim = ",";
    resume_t resume;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    resume.num_fields = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, delim);
        while (token!= NULL) {
            if (resume.num_fields >= MAX_NUM_FIELDS) {
                printf("Error: maximum number of fields exceeded\n");
                exit(1);
            }
            strcpy(resume.fields[resume.num_fields].field, token);
            resume.fields[resume.num_fields].length = strlen(token);
            resume.num_fields++;
            token = strtok(NULL, delim);
        }
    }

    fclose(fp);

    // print the resume fields
    printf("Name: %.*s\n", resume.fields[0].length, resume.fields[0].field);
    printf("Address: %.*s\n", resume.fields[1].length, resume.fields[1].field);
    printf("Phone: %.*s\n", resume.fields[2].length, resume.fields[2].field);
    printf("Email: %.*s\n", resume.fields[3].length, resume.fields[3].field);

    return 0;
}