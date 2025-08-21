//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYWORDS 10
#define MAX_EMAIL_LEN 256
#define KEYWORD_LEN 32

char keywords[MAX_KEYWORDS][KEYWORD_LEN];
int num_keywords = 0;

void load_keywords() {
    FILE *fp;
    char line[128];

    fp = fopen("keywords.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open keywords file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        int len = strlen(line);
        if (len > KEYWORD_LEN) {
            printf("Warning: Keyword too long: %s\n", line);
            continue;
        }
        strcpy(keywords[num_keywords], line);
        num_keywords++;
    }

    fclose(fp);
}

int contains_keyword(const char *email, const char *keyword) {
    int email_len = strlen(email);
    int keyword_len = strlen(keyword);

    for (int i = 0; i <= email_len - keyword_len; i++) {
        int j;
        for (j = 0; j < keyword_len && email[i + j] != keyword[j]; j++);
        if (j == keyword_len) return 1;
    }

    return 0;
}

int main() {
    load_keywords();
    char email[MAX_EMAIL_LEN];

    printf("Enter an email to check for spam:\n");
    scanf("%s", email);

    for (int i = 0; i < num_keywords; i++) {
        if (contains_keyword(email, keywords[i])) {
            printf("Warning: Email contains keyword %s. Possible spam.\n", keywords[i]);
            break;
        }
    }

    printf("Email is clean.\n");

    return 0;
}