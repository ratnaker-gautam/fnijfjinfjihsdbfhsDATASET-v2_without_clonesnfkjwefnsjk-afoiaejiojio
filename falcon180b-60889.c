//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_RESUME_SIZE 2048

struct resume {
    char name[MAX_LINE_SIZE];
    char address[MAX_LINE_SIZE];
    char phone[MAX_LINE_SIZE];
    char email[MAX_LINE_SIZE];
    char skills[MAX_LINE_SIZE];
};

struct token {
    char *value;
    int size;
};

struct token *get_next_token(char *line) {
    struct token *token = (struct token *) malloc(sizeof(struct token));
    char *word = strtok(line, " ");
    token->value = word;
    token->size = strlen(word);
    return token;
}

struct resume *parse_resume(char *data) {
    struct resume *resume = (struct resume *) malloc(sizeof(struct resume));
    char *line = strtok(data, "\n");
    while (line!= NULL) {
        struct token *token = get_next_token(line);
        if (token->size > 0 && strcmp(token->value, "Name:") == 0) {
            strcpy(resume->name, get_next_token(line)->value);
        } else if (token->size > 0 && strcmp(token->value, "Address:") == 0) {
            strcpy(resume->address, get_next_token(line)->value);
        } else if (token->size > 0 && strcmp(token->value, "Phone:") == 0) {
            strcpy(resume->phone, get_next_token(line)->value);
        } else if (token->size > 0 && strcmp(token->value, "Email:") == 0) {
            strcpy(resume->email, get_next_token(line)->value);
        } else if (token->size > 0 && strcmp(token->value, "Skills:") == 0) {
            strcpy(resume->skills, get_next_token(line)->value);
        }
        line = strtok(NULL, "\n");
    }
    return resume;
}

int main() {
    char *data = "Name: John Doe\nAddress: 123 Main St\nPhone: 555-1234\nEmail: john.doe@example.com\nSkills: programming, leadership\n";
    struct resume *resume = parse_resume(data);
    printf("Name: %s\n", resume->name);
    printf("Address: %s\n", resume->address);
    printf("Phone: %s\n", resume->phone);
    printf("Email: %s\n", resume->email);
    printf("Skills: %s\n", resume->skills);
    return 0;
}