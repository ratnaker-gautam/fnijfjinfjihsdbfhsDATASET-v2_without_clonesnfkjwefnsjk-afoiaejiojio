//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYWORDS 50
#define MAX_LINE_LENGTH 256

// Predefined list of spam keywords
char *keywords[MAX_KEYWORDS] = {
    "viagra", "cialis", "levitra", "free", "money", "win", "prize", "offer", "lottery", "dollar", "gift", "bonus", "best offer", "discount", "sale", "pills", "health", "weight loss", "herbal remedy", "cheap", "make money", "loan", "credit card", "online casino", "porn", "sex", "xxx"
};

// Function to check if a given word is present in a string
int contains_keyword(char *str, char *keyword) {
    size_t keyword_len = strlen(keyword);
    size_t str_len = strlen(str);

    if (str_len < keyword_len) {
        return 0;
    }

    return strncmp(str, keyword, keyword_len) == 0;
}

// Function to process a single line of an email message
int process_line(char *line) {
    int spam = 0;

    for (int i = 0; i < MAX_KEYWORDS && !spam; i++) {
        if (contains_keyword(line, keywords[i])) {
            spam = 1;
        }
    }

    return spam;
}

// Function to read and process a single email message
void process_email(char *email) {
    char *token = strtok(email, "\n");

    while (token != NULL) {
        if (process_line(token)) {
            printf("%s: SPAM\n", email);
            break;
        }
        token = strtok(NULL, "\n");
    }
}

int main() {
    char email[1024];

    printf("Enter an email message:\n");
    fgets(email, sizeof(email), stdin);

    // Remove the newline character from the end of the email message
    size_t len = strlen(email);
    if (len > 0 && email[len - 1] == '\n') {
        email[len - 1] = '\0';
    }

    process_email(email);

    return 0;
}