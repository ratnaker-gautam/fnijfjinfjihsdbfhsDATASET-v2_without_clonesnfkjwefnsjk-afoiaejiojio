//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_PORT 21
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command, char *response) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
    
    read(sockfd, response, BUFFER_SIZE);
}

void ftp_login(int sockfd, const char *username, const char *password) {
    char response[BUFFER_SIZE];
    
    // Send USER command
    snprintf(response, sizeof(response), "USER %s", username);
    send_command(sockfd, response, response);
    printf("Server: %s", response);
    
    // Send PASS command
    snprintf(response, sizeof(response), "PASS %s", password);
    send_command(sockfd, response, response);
    printf("Server: %s", response);
    
    // Check for login success
    if (strstr(response, "230") == NULL) {
        fprintf(stderr, "Login failed\n");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
}

void ftp_list(int sockfd) {
    char response[BUFFER_SIZE];
    
    // Send PASV command for passive mode
    send_command(sockfd, "PASV", response);
    printf("Server: %s", response);
    
    int p1, p2, port;
    // Extract port from PASV response
    sscanf(strstr(response, "(") + 1, "%*d,%*d,%*d,%*d,%d,%d", &p1, &p2);
    port = (p1 << 8) + p2;

    // Connect to the data port
    int data_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in data_addr;
    data_addr.sin_family = AF_INET;
    data_addr.sin_port = htons(port);
    data_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // Set to server's IP

    if (connect(data_sockfd, (struct sockaddr *)&data_addr, sizeof(data_addr)) < 0) {
        error("Data socket connect failed");
    }

    // Send LIST command
    send_command(sockfd, "LIST", response);
    printf("Server: %s", response);
  
    // Read directory listing
    while (read(data_sockfd, response, sizeof(response)) > 0) {
        printf("%s", response);
    }
    
    close(data_sockfd);
    // Read ending response
    read(sockfd, response, BUFFER_SIZE);
    printf("Server: %s", response);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <ftp_server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    const char *ftp_server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];
    
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    
    if (inet_pton(AF_INET, ftp_server, &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address/ Address not supported\n");
        exit(EXIT_FAILURE);
    }
    
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection to server failed");
    }
    
    char response[BUFFER_SIZE];
    read(sockfd, response, BUFFER_SIZE);
    printf("Server: %s", response);
    
    ftp_login(sockfd, username, password);
    ftp_list(sockfd);
    
    // Logout
    send_command(sockfd, "QUIT", response);
    printf("Server: %s", response);
    
    close(sockfd);
    return 0;
}