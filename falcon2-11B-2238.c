//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct resume_record {
    char name[100];
    char position[100];
    char company[100];
    char skills[100];
    char education[100];
};

struct resume_record parse_resume(char* resume) {
    struct resume_record record;

    char* start = strstr(resume, "Name:");
    if (!start) {
        return record;
    }

    start += 5;
    strcpy(record.name, start);

    start = strstr(start, "Position:");
    if (!start) {
        return record;
    }

    start += 7;
    strcpy(record.position, start);

    start = strstr(start, "Company:");
    if (!start) {
        return record;
    }

    start += 8;
    strcpy(record.company, start);

    start = strstr(start, "Skills:");
    if (!start) {
        return record;
    }

    start += 6;
    strcpy(record.skills, start);

    start = strstr(start, "Education:");
    if (!start) {
        return record;
    }

    start += 9;
    strcpy(record.education, start);

    return record;
}

int main() {
    char resume[] = "Name: John Smith\nPosition: Software Engineer\nCompany: Acme Corp\nSkills: C, Java, Python\nEducation: B.S. in Computer Science, MIT\n";

    struct resume_record record = parse_resume(resume);

    printf("Name: %s\nPosition: %s\nCompany: %s\nSkills: %s\nEducation: %s\n\n",
           record.name, record.position, record.company, record.skills, record.education);

    return 0;
}