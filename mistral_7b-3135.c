//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

char name[MAX_NAME_LENGTH];
char email[MAX_EMAIL_LENGTH];

void get_email(char email_input[MAX_EMAIL_LENGTH]) {
    strcpy(email, email_input);
}

int detect_spam(char email[MAX_EMAIL_LENGTH]) {
    int spam_score = 0;

    analyze_email(email);

    if (strstr(email, "viagra") != NULL || strstr(email, "cialis") != NULL) {
        spam_score += 10;
    }

    if (strstr(email, "money") != NULL || strstr(email, "offer") != NULL) {
        spam_score += 5;
    }

    if (strstr(email, "@") == NULL) {
        spam_score += 2;
    }

    if (strchr(email, ' ') != NULL) {
        spam_score += 3;
    }

    if (strlen(email) > 50) {
        spam_score += 4;
    }

    return spam_score;
}

void print_result(int result) {
    if (result > 15) {
        printf("Suspicious email detected!\n");
    } else {
        printf("Email is safe.\n");
    }
}

void extract_name(char email[MAX_EMAIL_LENGTH]) {
    int start = 0, end = 0;
    int i = 0;

    for (i = 0; i < strlen(email); i++) {
        if (email[i] == '<') {
            start = i + 1;
            break;
        }
    }

    for (i = start; i < strlen(email); i++) {
        if (email[i] == '>') {
            end = i;
            break;
        }
        if (isalpha(email[i])) {
            name[i - start] = email[i];
        }
    }

    name[i - start] = '\0';
}

void analyze_email(char email[MAX_EMAIL_LENGTH]) {
    extract_name(email);
    printf("Name: %s\n", name);
}

int main() {
    char input_email[MAX_EMAIL_LENGTH];

    printf("Enter an email address: ");
    scanf("%s", input_email);

    get_email(input_email);

    int result = detect_spam(email);

    print_result(result);

    return 0;
}