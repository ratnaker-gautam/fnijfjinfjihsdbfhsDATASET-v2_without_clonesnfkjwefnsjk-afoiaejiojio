//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Resume {
    char name[100];
    int age;
    char gender;
    char contact[20];
    char address[200];
    char education[200];
    char skills[500];
} resume;

void parse_line(char *line, resume *r) {
    char *token = strtok(line, ": ");
    if (!token) return;

    token = strtok(NULL, ": ");
    if (!token) return;

    if (strcmp(token, "Name") == 0)
        strcpy(r->name, strtok(NULL, ":"));
    else if (strcmp(token, "Age") == 0)
        sscanf(strtok(NULL, ":"), "%d", &r->age);
    else if (strcmp(token, "Gender") == 0)
        r->gender = strtok(NULL, " ")[0];
    else if (strcmp(token, "Contact") == 0)
        strcpy(r->contact, strtok(NULL, ":"));
    else if (strcmp(token, "Address") == 0)
        strcpy(r->address, strtok(NULL, ":"));
    else if (strcmp(token, "Education") == 0) {
        strcpy(r->education, strtok(NULL, "\n"));
        parse_line(strtok(NULL, "\n"), r);
    }
    else if (strcmp(token, "Skills") == 0) {
        strcpy(r->skills, strtok(NULL, "\n"));
        while (*strtok(NULL, "\n")) {}
    }
}

int main() {
    FILE *fp;
    char filename[50] = "resume.txt";
    resume r;
    char line[1000];

    fp = fopen(filename, "r");
    if (!fp) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        parse_line(line, &r);
        printf("Name: %s\n", r.name);
        printf("Age: %d\n", r.age);
        printf("Gender: %c\n", r.gender);
        printf("Contact: %s\n", r.contact);
        printf("Address: %s\n", r.address);
        printf("Education: %s\n", r.education);
        printf("Skills: %s\n", r.skills);
        printf("\n");
        memset(&r, 0, sizeof(resume));
    }

    fclose(fp);
    return 0;
}