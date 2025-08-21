//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_COMMAND_LEN 512

int main(int argc, char *argv[]) {
    char hostname[MAX_LINE_LEN];
    char username[MAX_LINE_LEN];
    char password[MAX_LINE_LEN];
    char command[MAX_COMMAND_LEN];
    char response[MAX_LINE_LEN];
    int port;
    FILE *socket;

    // Prompt user for POP3 server details
    printf("Enter POP3 server hostname: ");
    fgets(hostname, MAX_LINE_LEN, stdin);
    printf("Enter username: ");
    fgets(username, MAX_LINE_LEN, stdin);
    printf("Enter password: ");
    fgets(password, MAX_LINE_LEN, stdin);

    // Convert hostname to lowercase
    for (int i = 0; i < strlen(hostname); i++) {
        if (isalpha(hostname[i])) {
            hostname[i] = tolower(hostname[i]);
        }
    }

    // Connect to POP3 server
    socket = fopen(hostname, "r+");
    if (socket == NULL) {
        printf("Error: Could not connect to server.\n");
        exit(1);
    }

    // Authenticate with server
    sprintf(command, "USER %s\r\n", username);
    fputs(command, socket);
    fgets(response, MAX_LINE_LEN, socket);

    sprintf(command, "PASS %s\r\n", password);
    fputs(command, socket);
    fgets(response, MAX_LINE_LEN, socket);

    // Send LIST command to retrieve message list
    sprintf(command, "LIST\r\n");
    fputs(command, socket);
    fgets(response, MAX_LINE_LEN, socket);

    // Parse message list and display to user
    int message_count = 0;
    char *message_list = strtok(response, "\r\n");
    while (message_list!= NULL) {
        printf("Message %d: %s\n", ++message_count, message_list);
        message_list = strtok(NULL, "\r\n");
    }

    // Close connection to server
    fclose(socket);
    printf("Connection closed.\n");

    return 0;
}