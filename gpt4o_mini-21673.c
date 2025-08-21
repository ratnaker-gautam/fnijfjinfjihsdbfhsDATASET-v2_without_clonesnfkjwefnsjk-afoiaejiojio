//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024
#define FTP_PORT 21

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sock, const char *cmd) {
    if (send(sock, cmd, strlen(cmd), 0) < 0) {
        error("Failed to send command");
    }
}

void receive_response(int sock) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    int n = recv(sock, buffer, BUFFER_SIZE - 1, 0);
    if (n < 0) {
        error("Failed to receive response");
    }
    printf("%s", buffer);
}

int main() {
    const char *ftp_server = "ftp.dlptest.com"; // Sample FTP server for testing
    int sock;
    struct sockaddr_in server_addr;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        error("Cannot create socket");
    }

    // Set server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    server_addr.sin_addr.s_addr = inet_addr("185.220.101.30"); // Example IP for testing FTP

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection error");
    }

    // Receive welcome message
    receive_response(sock);

    // User authentication
    send_command(sock, "USER dlptest\r\n");
    receive_response(sock);
    send_command(sock, "PASS rNrKYTX9g7z3RgJRMXEiN");
    receive_response(sock);

    // List files in the current directory
    send_command(sock, "PASV\r\n");
    receive_response(sock);
    // Here you would parse the response to get the data port, but for simplicity we'll skip parsing

    int data_sock = socket(AF_INET, SOCK_STREAM, 0); // Data socket for data connection
    if (data_sock < 0) {
        error("Cannot create data socket");
    }

    // Connecting to the server's data connection using a hardcoded address for testing
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1026); // Sample port, replace with actual from PASV response
    server_addr.sin_addr.s_addr = inet_addr("185.220.101.30"); // Example IP for testing FTP

    if (connect(data_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Data connection error");
    }

    // Send LIST command
    send_command(sock, "LIST\r\n");
    receive_response(sock);

    // Receive file listing
    char file_buffer[BUFFER_SIZE];
    memset(file_buffer, 0, BUFFER_SIZE);
    int n = recv(data_sock, file_buffer, BUFFER_SIZE - 1, 0);
    if (n < 0) {
        error("Failed to receive file listing");
    }
    printf("%s", file_buffer);

    // Close data connection
    close(data_sock);

    // Quit the FTP session
    send_command(sock, "QUIT\r\n");
    receive_response(sock);

    // Close control connection
    close(sock);
    
    return 0;
}