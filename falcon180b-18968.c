//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

struct field {
    char name[MAX_LINE_SIZE];
    char value[MAX_LINE_SIZE];
};

struct resume {
    int num_fields;
    struct field fields[100];
};

struct resume parse_resume(FILE *fp) {
    struct resume r = {0};
    char line[MAX_LINE_SIZE];
    char *name, *value;
    int i = 0;

    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        name = strtok(line, ":");
        value = strtok(NULL, ":");

        if (name!= NULL && value!= NULL) {
            strcpy(r.fields[i].name, name);
            strcpy(r.fields[i].value, value);
            i++;
        }
    }

    r.num_fields = i;
    return r;
}

void print_resume(struct resume r) {
    for (int i = 0; i < r.num_fields; i++) {
        printf("%s: %s\n", r.fields[i].name, r.fields[i].value);
    }
}

int main() {
    FILE *fp;
    struct resume r;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    r = parse_resume(fp);
    fclose(fp);

    print_resume(r);

    return 0;
}