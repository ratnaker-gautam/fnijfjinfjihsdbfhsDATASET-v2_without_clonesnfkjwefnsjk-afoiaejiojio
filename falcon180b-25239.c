//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

char *tokens[MAX_TOKENS];
int num_tokens = 0;

void parse_line(char *line) {
    char *token = strtok(line, " ");
    while (token!= NULL) {
        if (num_tokens >= MAX_TOKENS) {
            printf("Error: Too many tokens!\n");
            exit(1);
        }
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }
}

int main() {
    FILE *fp;
    char line[1024];
    char *name = NULL;
    char *email = NULL;
    char *phone = NULL;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file!\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            name = strtok(line, ":");
            name = strtok(NULL, ":");
        } else if (strstr(line, "Email:")!= NULL) {
            email = strtok(line, ":");
            email = strtok(NULL, ":");
        } else if (strstr(line, "Phone:")!= NULL) {
            phone = strtok(line, ":");
            phone = strtok(NULL, ":");
        } else {
            parse_line(line);
        }
    }

    if (name == NULL || email == NULL || phone == NULL) {
        printf("Error: Missing information!\n");
        exit(1);
    }

    printf("Name: %s\n", name);
    printf("Email: %s\n", email);
    printf("Phone: %s\n", phone);

    for (int i = 0; i < num_tokens; i++) {
        printf("Token %d: %s\n", i, tokens[i]);
    }

    fclose(fp);
    return 0;
}