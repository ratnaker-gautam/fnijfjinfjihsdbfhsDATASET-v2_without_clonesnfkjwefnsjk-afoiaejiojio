//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_COMMAND_LEN 256
#define MAX_USERNAME_LEN 64
#define MAX_PASSWORD_LEN 64
#define MAX_FILE_NAME_LEN 256

char username[MAX_USERNAME_LEN + 1] = "";
char password[MAX_PASSWORD_LEN + 1] = "";
char hostname[MAX_LINE_LEN + 1] = "";
char port[MAX_LINE_LEN + 1] = "";
char file_name[MAX_FILE_NAME_LEN + 1] = "";
char command[MAX_COMMAND_LEN + 1] = "";

void main() {
    char input[MAX_LINE_LEN + 1] = "";
    int i;
    FILE *file;

    printf("FTP Client\n");

    // Get username
    printf("Username: ");
    fgets(input, MAX_LINE_LEN, stdin);
    strcpy(username, input);
    strtok(username, "\n");

    // Get password
    printf("Password: ");
    fgets(input, MAX_LINE_LEN, stdin);
    strcpy(password, input);
    strtok(password, "\n");

    // Get hostname
    printf("Hostname: ");
    fgets(input, MAX_LINE_LEN, stdin);
    strcpy(hostname, input);
    strtok(hostname, "\n");

    // Get port
    printf("Port: ");
    fgets(input, MAX_LINE_LEN, stdin);
    strcpy(port, input);
    strtok(port, "\n");

    // Get file name
    printf("File name: ");
    fgets(input, MAX_LINE_LEN, stdin);
    strcpy(file_name, input);
    strtok(file_name, "\n");

    // Connect to FTP server
    sprintf(command, "ftp %s %s", hostname, port);
    system(command);

    // Login to FTP server
    sprintf(command, "user %s %s", username, password);
    system(command);

    // Get file from FTP server
    sprintf(command, "get %s", file_name);
    system(command);

    // Close connection to FTP server
    sprintf(command, "bye");
    system(command);

    printf("\nFile downloaded successfully!\n");
}