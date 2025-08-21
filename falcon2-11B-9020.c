//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to connect to POP3 server and authenticate user
void connect_to_pop3_server(char* server_address, char* user_name, char* password) {
    char command[100];
    int status = 0;

    sprintf(command, "USER %s %s", user_name, password);
    status = system(command);

    if (status == 0) {
        sprintf(command, "PASS %s", password);
        status = system(command);

        if (status == 0) {
            printf("Connected to POP3 server successfully!\n");
        } else {
            printf("Authentication failed!\n");
        }
    } else {
        printf("Failed to connect to POP3 server!\n");
    }
}

// Function to retrieve email messages from POP3 server
void retrieve_email_messages(char* server_address, char* user_name, char* password) {
    char command[100];
    int status = 0;

    sprintf(command, "STAT");
    status = system(command);

    if (status == 0) {
        printf("Email messages retrieved successfully!\n");
    } else {
        printf("Failed to retrieve email messages from POP3 server!\n");
    }
}

// Main function
int main() {
    char server_address[] = "mail.example.com";
    char user_name[] = "example@example.com";
    char password[] = "password123";

    connect_to_pop3_server(server_address, user_name, password);

    retrieve_email_messages(server_address, user_name, password);

    return 0;
}