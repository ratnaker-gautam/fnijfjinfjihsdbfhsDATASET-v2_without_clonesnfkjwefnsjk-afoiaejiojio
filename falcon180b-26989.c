//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char name[MAX_LINE_LENGTH];
    char address[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
} Contact;

typedef struct {
    int num_lines;
    Contact lines[MAX_NUM_LINES];
} Resume;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int line_num = 0;
    int num_lines = 0;
    Resume resume;

    fp = fopen("romeo_and_juliet.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line_num++;

        if (num_lines >= MAX_NUM_LINES) {
            printf("Error: Maximum number of lines exceeded.\n");
            exit(1);
        }

        if (strlen(line) > MAX_LINE_LENGTH) {
            printf("Error: Line %d is too long.\n", line_num);
            exit(1);
        }

        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        strcpy(resume.lines[num_lines].name, line);
        num_lines++;
    }

    fclose(fp);

    printf("Name: %s\n", resume.lines[0].name);
    printf("Address: %s\n", resume.lines[1].address);
    printf("Phone: %s\n", resume.lines[2].phone);
    printf("Email: %s\n", resume.lines[3].email);

    return 0;
}