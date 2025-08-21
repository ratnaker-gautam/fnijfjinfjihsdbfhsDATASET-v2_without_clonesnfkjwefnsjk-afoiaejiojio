//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 256

char *tokenize(char *line);
int is_valid_email(char *email);
int is_valid_phone(char *phone);
int is_valid_address(char *address);

struct resume {
    char name[MAX_LINE_LENGTH];
    char email[MAX_LINE_LENGTH];
    char phone[MAX_LINE_LENGTH];
    char address[MAX_LINE_LENGTH];
};

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    struct resume resume;
    int num_tokens;
    char *tokens[MAX_TOKENS];

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        num_tokens = 0;
        tokens[num_tokens++] = strtok(line, " ");
        while (num_tokens < MAX_TOKENS && tokens[num_tokens - 1]!= NULL) {
            tokens[num_tokens++] = strtok(NULL, " ");
        }

        if (num_tokens >= 4 &&
            is_valid_email(tokens[0]) &&
            is_valid_phone(tokens[1]) &&
            is_valid_address(tokens[2])) {

            strcpy(resume.name, tokens[0]);
            strcpy(resume.email, tokens[0]);
            strcpy(resume.phone, tokens[1]);
            strcpy(resume.address, tokens[2]);

            printf("Name: %s\n", resume.name);
            printf("Email: %s\n", resume.email);
            printf("Phone: %s\n", resume.phone);
            printf("Address: %s\n\n", resume.address);
        }
    }

    fclose(fp);
    return 0;
}

char *tokenize(char *line) {
    char *token = strtok(line, " ");
    while (token!= NULL) {
        line = token;
        token = strtok(line, " ");
    }
    return line;
}

int is_valid_email(char *email) {
    int i;
    for (i = 0; email[i]!= '\0'; i++) {
        if (!isalpha(email[i]) &&!isdigit(email[i]) && email[i]!= '.' && email[i]!= '_') {
            return 0;
        }
    }
    return 1;
}

int is_valid_phone(char *phone) {
    int i;
    for (i = 0; phone[i]!= '\0'; i++) {
        if (!isdigit(phone[i])) {
            return 0;
        }
    }
    return 1;
}

int is_valid_address(char *address) {
    int i;
    for (i = 0; address[i]!= '\0'; i++) {
        if (!isalpha(address[i]) &&!isdigit(address[i]) && address[i]!= '.' && address[i]!= '_' && address[i]!= '-') {
            return 0;
        }
    }
    return 1;
}