//MISTRAL-7B DATASET v1.0 Category: Resume Parsing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50
#define MAX_KEYWORDS 10
#define MAX_LINE_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char keywords[MAX_KEYWORDS][MAX_NAME_LEN];
    int num_keywords;
} Person;

void parse_line(char *line, Person *person) {
    char *token, name[MAX_NAME_LEN];
    int i;

    strcpy(name, "");
    person->num_keywords = 0;

    token = strtok(line, " \t\n\r,\\;");

    while (token != NULL) {
        if (strlen(token) > 0 && isalpha(token[0])) {
            strcpy(name, token);
            strcpy(person->name, name);
        } else if (person->num_keywords < MAX_KEYWORDS && strlen(token) > 0) {
            strcpy(person->keywords[person->num_keywords], token);
            person->num_keywords++;
        }

        token = strtok(NULL, " \t\n\r,\\;");
    }
}

int main(int argc, char **argv) {
    char line[MAX_LINE_LEN];
    Person person;

    if (argc < 2) {
        printf("Usage: %s < resume file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        parse_line(line, &person);
        printf("Name: %s\n", person.name);
        printf("Keywords:");

        for (int i = 0; i < person.num_keywords; i++) {
            printf(" %s", person.keywords[i]);
        }

        printf("\n");
        memset(&person, 0, sizeof(Person));
    }

    fclose(fp);
    return 0;
}