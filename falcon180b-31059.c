//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to remove leading/trailing whitespace from a string
void trim(char* str) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) {
            break;
        }
    }
    for (j = strlen(str) - 1; j >= i; j--) {
        if (!isspace(str[j])) {
            str[j + 1] = '\0';
            break;
        }
    }
}

// Function to split a string into words
int split(char* str, char** words) {
    int count = 0;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        words[count++] = token;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to send an email
void send_email(char* from, char* to, char* subject, char* body) {
    FILE* fp;
    fp = fopen("email.txt", "a");
    if (fp == NULL) {
        printf("Error: Unable to open email file.\n");
        exit(1);
    }
    fprintf(fp, "From: %s\n", from);
    fprintf(fp, "To: %s\n", to);
    fprintf(fp, "Subject: %s\n", subject);
    fprintf(fp, "\n%s", body);
    fprintf(fp, "\n");
    fclose(fp);
    printf("Email sent successfully.\n");
}

// Function to read emails
void read_emails(char* filename) {
    FILE* fp;
    char line[1024];
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Unable to open email file.\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        printf("%s", line);
    }
    fclose(fp);
}

int main() {
    // Example usage
    char from[] = "sender@example.com";
    char to[] = "recipient@example.com";
    char subject[] = "Test Email";
    char body[] = "Hello, world!";

    send_email(from, to, subject, body);
    read_emails("email.txt");

    return 0;
}