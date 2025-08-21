//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LEN 100

typedef struct {
    char *token;
    int token_len;
} Token;

void tokenize(char *str, Token *tokens, int max_tokens) {
    int i = 0;
    char *ptr = strtok(str, ",.-");
    while (ptr!= NULL && i < max_tokens) {
        tokens[i].token = malloc(strlen(ptr) + 1);
        strcpy(tokens[i].token, ptr);
        tokens[i].token_len = strlen(ptr);
        i++;
        ptr = strtok(NULL, ",.-");
    }
}

int main() {
    FILE *fp;
    char line[MAX_TOKEN_LEN];
    char *name = NULL;
    char *email = NULL;
    char *phone = NULL;
    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    while (fgets(line, MAX_TOKEN_LEN, fp)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            name = strtok(line, ":");
            name = strtok(NULL, ":");
        } else if (strstr(line, "Email:")!= NULL) {
            email = strtok(line, ":");
            email = strtok(NULL, ":");
        } else if (strstr(line, "Phone:")!= NULL) {
            phone = strtok(line, ":");
            phone = strtok(NULL, ":");
        }
    }
    fclose(fp);
    printf("Name: %s\n", name);
    printf("Email: %s\n", email);
    printf("Phone: %s\n", phone);
    return 0;
}