//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 21
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int connect_to_server(const char *hostname) {
    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("ERROR opening socket");
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting to server");
    }

    return sockfd;
}

void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", command);
    send(sockfd, buffer, strlen(buffer), 0);
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);
}

void interactive_ftp_client(const char *hostname) {
    int sockfd = connect_to_server(hostname);
    char command[BUFFER_SIZE];

    // Receive server greeting
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    printf("%s", buffer);

    while (1) {
        printf("ftp> ");
        // Get user input
        if (!fgets(command, sizeof(command), stdin)) {
            break; // EOF or error
        }

        // Strip newline character
        command[strcspn(command, "\n")] = '\0';

        // Handle the basic FTP commands
        if (strcmp(command, "exit") == 0) {
            break; // Exit command
        } else if (strncmp(command, "USER", 4) == 0) {
            send_command(sockfd, command);
        } else if (strncmp(command, "PASS", 4) == 0) {
            send_command(sockfd, command);
        } else if (strcmp(command, "LIST") == 0) {
            send_command(sockfd, "PASV");
            // Note: This is a simplified approach; normally you'd need to handle a second socket for data transfer
            send_command(sockfd, "LIST");
        } else if (strncmp(command, "RETR", 4) == 0) {
            send_command(sockfd, command);
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    send_command(sockfd, "QUIT");
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ftp-server>\n", argv[0]);
        exit(1);
    }

    interactive_ftp_client(argv[1]);
    return 0;
}