//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 21
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);  // FTP protocol requires CRLF
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = read(sockfd, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate the string
        printf("%s", buffer);
        if (strncmp(buffer + 3, "OK", 2) == 0 || strncmp(buffer + 3, "Error", 5) == 0) {
            break; // Break if we find OK or Error in response
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        exit(1);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    char password[100];

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    // Prepare the server address struct
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    // Connect to the FTP server
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting");
    }

    // Receive server response
    receive_response(sockfd);

    // Send USER command
    char user_command[1024];
    sprintf(user_command, "USER %s", username);
    send_command(sockfd, user_command);
    receive_response(sockfd);

    // Ask for password
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove trailing newline

    // Send PASS command
    char pass_command[1024];
    sprintf(pass_command, "PASS %s", password);
    send_command(sockfd, pass_command);
    receive_response(sockfd);

    // Send LIST command to retrieve file list
    send_command(sockfd, "LIST");
    receive_response(sockfd);

    // Close the socket
    close(sockfd);

    return 0;
}