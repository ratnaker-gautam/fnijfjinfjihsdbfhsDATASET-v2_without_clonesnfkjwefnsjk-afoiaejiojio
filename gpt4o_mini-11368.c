//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 21

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Function to connect to FTP server
int connect_to_server(const char *server_ip) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handle_error("Socket creation failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to server failed");
    }

    return sockfd;
}

// Function to receive server response
void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int n = read(sockfd, buffer, sizeof(buffer) - 1);
    if (n < 0) {
        handle_error("Read from server failed");
    }
    buffer[n] = '\0';
    printf("Server: %s", buffer);
}

// Function to send a command to the server
void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    printf("Client: %s", command);
    receive_response(sockfd);
}

// Function for login process
void login(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(sockfd, command);

    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(sockfd, command);
}

// Function to list files in the directory
void list_files(int sockfd) {
    send_command(sockfd, "PASV\r\n");
    // Extract IP address and port from the server response (omitted for simplicity)
    
    send_command(sockfd, "NLST\r\n");
}

// Function to upload a file
void upload_file(int sockfd, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        handle_error("File open failed");
    }

    send_command(sockfd, "STOR filename\r\n");  // Replace with actual filename command
    char buffer[BUFFER_SIZE];
    size_t bytesRead;

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        write(sockfd, buffer, bytesRead);
    }

    fclose(file);
    printf("File uploaded successfully.\n");
}

// Function to download a file
void download_file(int sockfd, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        handle_error("File open failed");
    }

    send_command(sockfd, "RETR filename\r\n");  // Replace with actual filename command
    char buffer[BUFFER_SIZE];
    ssize_t bytesRead;

    while ((bytesRead = read(sockfd, buffer, sizeof(buffer))) > 0) {
        fwrite(buffer, 1, bytesRead, file);
    }

    fclose(file);
    printf("File downloaded successfully.\n");
}

int main() {
    const char *server_ip = "127.0.0.1"; // FTP server IP
    const char *username = "user"; // FTP username
    const char *password = "pass"; // FTP password

    int sockfd = connect_to_server(server_ip);
    receive_response(sockfd); // Welcome message

    login(sockfd, username, password);

    // List files in the current directory
    list_files(sockfd);

    // Example upload and download operations
    upload_file(sockfd, "example.txt");
    download_file(sockfd, "example.txt");

    close(sockfd);
    printf("Connection closed. Thank you for using the FTP client!\n");
    return 0;
}