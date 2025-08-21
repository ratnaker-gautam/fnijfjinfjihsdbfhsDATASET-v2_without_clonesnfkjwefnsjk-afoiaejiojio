//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 50

// Token data structure
typedef struct {
    char *value;
    int length;
} Token;

// Function to split a string into tokens
int split(char *input, Token *tokens) {
    int count = 0;
    char *token = strtok(input, " ");

    while (token!= NULL) {
        if (count >= MAX_TOKENS) {
            printf("Error: Too many tokens\n");
            return -1;
        }

        if (strlen(token) >= MAX_TOKEN_LENGTH) {
            printf("Error: Token too long\n");
            return -1;
        }

        tokens[count].value = token;
        tokens[count].length = strlen(token);
        count++;

        token = strtok(NULL, " ");
    }

    return count;
}

// Function to parse a resume and extract relevant information
void parse_resume(char *input, char *name, char *email, char *phone) {
    Token tokens[MAX_TOKENS];
    int count = split(input, tokens);

    if (count == -1) {
        return;
    }

    // Extract name
    if (count >= 2 && strcasecmp(tokens[0].value, "Name") == 0) {
        strcpy(name, tokens[1].value);
    } else {
        strcpy(name, "");
    }

    // Extract email
    if (count >= 3 && strcasecmp(tokens[1].value, "Email") == 0) {
        strcpy(email, tokens[2].value);
    } else {
        strcpy(email, "");
    }

    // Extract phone number
    if (count >= 4 && strcasecmp(tokens[2].value, "Phone") == 0) {
        strcpy(phone, tokens[3].value);
    } else {
        strcpy(phone, "");
    }
}

int main() {
    char resume[] = "Name: John Doe\nEmail: john.doe@example.com\nPhone: 555-1234";
    char name[MAX_TOKEN_LENGTH];
    char email[MAX_TOKEN_LENGTH];
    char phone[MAX_TOKEN_LENGTH];

    parse_resume(resume, name, email, phone);

    printf("Name: %s\n", name);
    printf("Email: %s\n", email);
    printf("Phone: %s\n", phone);

    return 0;
}