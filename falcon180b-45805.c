//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

// Function to trim leading and trailing whitespace from a string
void trim(char* str) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        if (!isspace(str[i])) {
            break;
        }
    }
    for (j = strlen(str) - 1; j >= 0; j--) {
        if (!isspace(str[j])) {
            str[j + 1] = '\0';
            break;
        }
    }
}

int main() {
    char host[MAX_LINE_SIZE];
    char username[MAX_LINE_SIZE];
    char password[MAX_LINE_SIZE];
    char command[MAX_LINE_SIZE];
    char response[MAX_LINE_SIZE];
    char line[MAX_LINE_SIZE];
    char* token;
    FILE* fp;

    // Prompt user for host, username, and password
    printf("Enter IMAP host: ");
    fgets(host, MAX_LINE_SIZE, stdin);
    trim(host);

    printf("Enter username: ");
    fgets(username, MAX_LINE_SIZE, stdin);
    trim(username);

    printf("Enter password: ");
    fgets(password, MAX_LINE_SIZE, stdin);
    trim(password);

    // Connect to IMAP server
    fp = popen("openssl s_client -crlf -quiet -connect %s:993", "r");
    if (fp == NULL) {
        printf("Error connecting to IMAP server.\n");
        return 1;
    }

    // Authenticate with IMAP server
    sprintf(command, "a login %s %s\r\n", username, password);
    fputs(command, fp);
    fgets(response, MAX_LINE_SIZE, fp);
    trim(response);

    // Check for authentication failure
    if (strstr(response, "NO")!= NULL) {
        printf("Authentication failed.\n");
        return 1;
    }

    // Loop for user input and IMAP commands
    while (1) {
        printf("> ");
        fgets(line, MAX_LINE_SIZE, stdin);
        trim(line);

        // Exit loop on quit command
        if (strcmp(line, "quit") == 0) {
            break;
        }

        // Send IMAP command
        sprintf(command, "%s\r\n", line);
        fputs(command, fp);
        fgets(response, MAX_LINE_SIZE, fp);
        trim(response);

        // Print response
        printf("%s", response);
    }

    // Close connection to IMAP server
    pclose(fp);

    return 0;
}