//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 4096
#define FTP_PORT 21

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void ftp_connect(const char* server_ip, int* sockfd) {
    struct sockaddr_in server_addr;

    // Create socket
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) 
        error("Error opening socket");

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) 
        error("Invalid address/ Address not supported");

    // Connect to FTP server
    if (connect(*sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) 
        error("Connection failed");
}

void ftp_login(int sockfd, const char* username, const char* password) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read server response
    bytes_read = read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0'; // Null-terminate buffer
    printf("Server: %s", buffer);

    // Send username
    sprintf(buffer, "USER %s\r\n", username);
    write(sockfd, buffer, strlen(buffer));

    // Read server response
    bytes_read = read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0';
    printf("Server: %s", buffer);

    // Send password
    sprintf(buffer, "PASS %s\r\n", password);
    write(sockfd, buffer, strlen(buffer));

    // Read server response
    bytes_read = read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0';
    printf("Server: %s", buffer);
}

void ftp_upload(int sockfd, const char* filename) {
    char buffer[BUFFER_SIZE];
    FILE* file = fopen(filename, "rb");
    if (file == NULL) 
        error("File open error");

    // Prepare for data transfer
    sprintf(buffer, "TYPE I\r\n");
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer)); // read response

    sprintf(buffer, "STOR %s\r\n", filename);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer)); // read response

    // Send file contents
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        write(sockfd, buffer, bytes_read);
    }

    fclose(file);
    printf("File %s uploaded successfully\n", filename);
}

void ftp_quit(int sockfd) {
    char buffer[BUFFER_SIZE];
    sprintf(buffer, "QUIT\r\n");
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer)); // read response
    printf("Connection closed\n");
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <server_ip> <username> <password> <filename>\n", argv[0]);
        exit(1);
    }

    int sockfd;
    const char* server_ip = argv[1];
    const char* username = argv[2];
    const char* password = argv[3];
    const char* filename = argv[4];

    // Establish FTP connection
    ftp_connect(server_ip, &sockfd);
    
    // Login to the FTP server
    ftp_login(sockfd, username, password);

    // Upload file to FTP server
    ftp_upload(sockfd, filename);

    // Quit the FTP server
    ftp_quit(sockfd);
    
    close(sockfd);
    return 0;
}