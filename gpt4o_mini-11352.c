//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 110  // Default POP3 port

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void configure_settings(char *server_address, int *port) {
    printf("Enter POP3 server address: ");
    fgets(server_address, BUFFER_SIZE, stdin);
    server_address[strcspn(server_address, "\n")] = 0; // Remove newline

    printf("Enter POP3 server port (default: %d): ", SERVER_PORT);
    char port_input[10];
    fgets(port_input, sizeof(port_input), stdin);
    if (strlen(port_input) > 1) {
        *port = atoi(port_input);
    }
}

int connect_to_pop3(const char *server_address, int port) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Failed to create socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server_address, &server_addr.sin_addr) <= 0) {
        error("Invalid address or address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    return sockfd;
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
}

void receive_response(int sockfd, char *response, size_t size) {
    memset(response, 0, size);
    recv(sockfd, response, size - 1, 0);
    printf("Server Response: %s\n", response);
}

void authenticate(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(sockfd, command);
    char response[BUFFER_SIZE];
    receive_response(sockfd, response, sizeof(response));

    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(sockfd, command);
    receive_response(sockfd, response, sizeof(response));
}

void list_email_subjects(int sockfd) {
    char command[] = "LIST\r\n";
    send_command(sockfd, command);
    
    char response[BUFFER_SIZE];
    while (1) {
        receive_response(sockfd, response, sizeof(response));
        if (strstr(response, "+OK") || strstr(response, "-ERR")) {
            break;
        }
        printf("Email: %s", response);
    }
}

int main() {
    char server_address[BUFFER_SIZE];
    int port = SERVER_PORT;
    
    configure_settings(server_address, &port);

    int sockfd = connect_to_pop3(server_address, port);
    
    char response[BUFFER_SIZE];
    receive_response(sockfd, response, sizeof(response));

    char username[BUFFER_SIZE];
    char password[BUFFER_SIZE];

    printf("Enter your username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    authenticate(sockfd, username, password);
    
    list_email_subjects(sockfd);

    send_command(sockfd, "QUIT\r\n");
    receive_response(sockfd, response, sizeof(response));

    close(sockfd);
    return 0;
}