//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>
#include <fcntl.h>

#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void ftp_command(int sockfd, const char *cmd) {
    if (send(sockfd, cmd, strlen(cmd), 0) < 0) {
        error("Failed to send command");
    }
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    int n = recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    if (n < 0) {
        error("Failed to receive response");
    }
    
    printf("Server Response: %s\n", buffer);
}

void ftp_login(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];
    
    snprintf(buffer, BUFFER_SIZE, "USER %s\r\n", username);
    ftp_command(sockfd, buffer);
    receive_response(sockfd);
    
    snprintf(buffer, BUFFER_SIZE, "PASS %s\r\n", password);
    ftp_command(sockfd, buffer);
    receive_response(sockfd);
}

void ftp_list(int sockfd) {
    ftp_command(sockfd, "PASV\r\n");
    receive_response(sockfd);

    // Assume the server responded with "227 Entering Passive Mode (h1,h2,h3,h4,p1,p2)"
    // Here we would parse the IP and port for passive mode (omitted for brevity)
    
    ftp_command(sockfd, "LIST\r\n");
    receive_response(sockfd);
}

void ftp_get(int sockfd, const char *filename) {
    ftp_command(sockfd, "PASV\r\n");
    receive_response(sockfd);
    
    // Here we would continue to gather the passive IP and port data (omitted for brevity) 
    
    char cmd[BUFFER_SIZE];
    snprintf(cmd, BUFFER_SIZE, "RETR %s\r\n", filename);
    ftp_command(sockfd, cmd);
    receive_response(sockfd);
    
    // For simplicity, assume we receive the file data directly after the command
   
    // Normally you would read this data from the socket into a file
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        error("Failed to open file");
    }
    
    char file_buffer[BUFFER_SIZE];
    int bytes_received;
    
    while ((bytes_received = recv(sockfd, file_buffer, BUFFER_SIZE, 0)) > 0) {
        fwrite(file_buffer, sizeof(char), bytes_received, file);
        memset(file_buffer, 0, BUFFER_SIZE);
    }
  
    fclose(file);
}

void ftp_quit(int sockfd) {
    ftp_command(sockfd, "QUIT\r\n");
    receive_response(sockfd);
    close(sockfd);
}

int main() {
    const char *ftp_server = "127.0.0.1"; // Replace with your FTP server IP
    const char *username = "your_username"; // Your ftp username
    const char *password = "your_password"; // Your ftp password
    
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Could not create socket");
    }
    
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(21); // FTP port
    inet_pton(AF_INET, ftp_server, &server_addr.sin_addr);
    
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Could not connect to server");
    }
    
    receive_response(sockfd);
    
    ftp_login(sockfd, username, password);
    ftp_list(sockfd);
    
    // Replace "example.txt" with an actual file from your server
    ftp_get(sockfd, "example.txt"); 
    
    ftp_quit(sockfd);
    
    return 0;
}