//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <ctype.h>

#define BUFFER_SIZE 4096
#define FTP_PORT 21

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void strToUpper(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void sendCommand(int sockfd, const char *cmd) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", cmd);
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        error("ERROR sending command");
    }
    // Optional: Print server response
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);
}

void connectToFtpServer(const char *hostname, const char *username, const char *password) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR connecting to FTP server");
    }

    // Receive the server's welcome message
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server Response: %s", buffer);

    // Send USER command
    char user_cmd[BUFFER_SIZE];
    snprintf(user_cmd, sizeof(user_cmd), "USER %s", username);
    sendCommand(sockfd, user_cmd);

    // Send PASS command
    char pass_cmd[BUFFER_SIZE];
    snprintf(pass_cmd, sizeof(pass_cmd), "PASS %s", password);
    sendCommand(sockfd, pass_cmd);

    // Enter into passive mode
    sendCommand(sockfd, "PASV");

    // Sending a LIST command to retrieve the directory listing
    sendCommand(sockfd, "LIST");

    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    connectToFtpServer(hostname, username, password);
    
    return EXIT_SUCCESS;
}