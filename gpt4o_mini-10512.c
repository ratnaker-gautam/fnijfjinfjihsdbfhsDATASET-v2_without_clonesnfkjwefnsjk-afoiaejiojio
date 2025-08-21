//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 110
#define BUFFER_SIZE 1024

void trim_newline(char *str) {
    char *pos;
    if ((pos=strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

void send_command(int socket, const char *command) {
    send(socket, command, strlen(command), 0);
}

void receive_response(int socket, char *buffer) {
    recv(socket, buffer, BUFFER_SIZE - 1, 0);
    buffer[BUFFER_SIZE - 1] = '\0';  // ensure null termination
    trim_newline(buffer);
}

void pop3_authenticate(int socket, const char *user, const char *pass) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // User command
    snprintf(command, sizeof(command), "USER %s\r\n", user);
    send_command(socket, command); 
    receive_response(socket, response);
    printf("Server: %s\n", response);

    // Pass command
    snprintf(command, sizeof(command), "PASS %s\r\n", pass);
    send_command(socket, command);
    receive_response(socket, response);
    printf("Server: %s\n", response);

    if (strncmp(response, "+OK", 3) != 0) {
        fprintf(stderr, "Authentication failed.\n");
        exit(EXIT_FAILURE);
    }
}

void list_emails(int socket) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // List command
    send_command(socket, "LIST\r\n");
    receive_response(socket, response);
    printf("Server: %s\n", response);

    if (strncmp(response, "+OK", 3) != 0) {
        fprintf(stderr, "Failed to list emails.\n");
        exit(EXIT_FAILURE);
    }

    // Print emails
    while (1) {
        receive_response(socket, response);
        if (strcmp(response, ".") == 0) {
            break;  // End of list
        }
        printf("%s\n", response);
    }
}

void retrieve_email(int socket, int email_number) {
    char command[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Retr command
    snprintf(command, sizeof(command), "RETR %d\r\n", email_number);
    send_command(socket, command);
    receive_response(socket, response);
    printf("Server: %s\n", response);

    if (strncmp(response, "+OK", 3) != 0) {
        fprintf(stderr, "Failed to retrieve email %d.\n", email_number);
        exit(EXIT_FAILURE);
    }

    // Print email content
    while (1) {
        receive_response(socket, response);
        if (strcmp(response, ".") == 0) {
            break;  // End of email content
        }
        printf("%s\n", response);
    }
}

void close_connection(int socket) {
    send_command(socket, "QUIT\r\n");
    char response[BUFFER_SIZE];
    receive_response(socket, response);
    printf("Server: %s\n", response);
    close(socket);
}

int main() {
    const char *hostname = "your.mailserver.com"; // Please replace with your mail server
    const char *username = "your-email@example.com"; // Replace with your email
    const char *password = "your-password"; // Use strong password

    int sock;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Define server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(hostname); // Resolve hostname

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return EXIT_FAILURE;
    }

    // Greet and authenticate
    char response[BUFFER_SIZE];
    receive_response(sock, response);
    printf("Server: %s\n", response);

    pop3_authenticate(sock, username, password);
    list_emails(sock);
    
    int email_to_retrieve = 1; // Retrieve the first email; you can modify as needed
    retrieve_email(sock, email_to_retrieve);

    close_connection(sock);
    return EXIT_SUCCESS;
}