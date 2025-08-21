//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char name[50];
    int age;
    char education[50];
} Person;

int main() {
    FILE *fp;
    char line[1000], *ptr;
    Person person;
    char *name, *age, *education;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Unable to open file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        ptr = strtok(line, " ");
        while (ptr!= NULL) {
            if (strcmp(ptr, "Name:") == 0) {
                name = strtok(NULL, " ");
                person.name[0] = '\0';
                strcat(person.name, name);
            } else if (strcmp(ptr, "Age:") == 0) {
                age = strtok(NULL, " ");
                person.age = atoi(age);
            } else if (strcmp(ptr, "Education:") == 0) {
                education = strtok(NULL, " ");
                person.education[0] = '\0';
                strcat(person.education, education);
            }
            ptr = strtok(NULL, " ");
        }
    }

    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Education: %s\n", person.education);

    fclose(fp);
    return 0;
}