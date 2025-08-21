//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024

struct person {
    char name[64];
    char email[64];
    char phone[16];
};

struct keyword {
    char *name;
    char *email;
    char *phone;
};

void add_keyword(struct keyword *keywords, char *name, char *email, char *phone) {
    keywords->name = strdup(name);
    keywords->email = strdup(email);
    keywords->phone = strdup(phone);
}

int parse_line(char *line, struct keyword *keywords, struct person *person) {
    char *token;
    int i = 0;

    while ((token = strtok(line, ","))!= NULL) {
        if (i >= 3) break;

        if (strcmp(token, "name") == 0) {
            strcpy(person->name, strtok(NULL, ","));
            i++;
        } else if (strcmp(token, "email") == 0) {
            strcpy(person->email, strtok(NULL, ","));
            i++;
        } else if (strcmp(token, "phone") == 0) {
            strcpy(person->phone, strtok(NULL, ","));
            i++;
        }
    }

    return i;
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LEN];
    struct keyword keywords = {0};
    struct person person = {0};

    add_keyword(&keywords, "name", "email", "phone");

    fp = fopen("resume.txt", "r");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        int num_keywords = parse_line(line, &keywords, &person);

        if (num_keywords == 3) {
            printf("Name: %s\n", person.name);
            printf("Email: %s\n", person.email);
            printf("Phone: %s\n\n", person.phone);
        }
    }

    fclose(fp);

    return 0;
}