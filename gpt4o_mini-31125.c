//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>

#define SERVER_PORT 21
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int connect_to_server(const char *hostname) {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("ERROR opening socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection Failed");
    }

    return sockfd;
}

void send_command(int sockfd, const char *command) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    snprintf(buffer, BUFFER_SIZE, "%s\r\n", command);
    
    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        error("ERROR sending command");
    }
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    
    int bytes_received = recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    if (bytes_received < 0) {
        error("ERROR receiving response");
    } else {
        printf("%s", buffer);
    }
}

void ftp_login(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];

    snprintf(command, BUFFER_SIZE, "USER %s", username);
    send_command(sockfd, command);
    receive_response(sockfd);

    snprintf(command, BUFFER_SIZE, "PASS %s", password);
    send_command(sockfd, command);
    receive_response(sockfd);
}

void ftp_list_files(int sockfd) {
    send_command(sockfd, "PASV");
    receive_response(sockfd);

    // Normally, you would extract the IP and port for the data connection from the PASV response.
    // For simplicity, we are skipping this here.

    send_command(sockfd, "LIST");
    receive_response(sockfd);
}

void ftp_download_file(int sockfd, const char *filename) {
    send_command(sockfd, "RETR");
    send_command(sockfd, filename);
    receive_response(sockfd);
    
    char buffer[BUFFER_SIZE];
    int file_fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file_fd < 0) {
        error("ERROR opening file");
    }
    
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0) {
            break; // No more data
        }
        write(file_fd, buffer, bytes_received);
    }
    close(file_fd);
}

void ftp_disconnect(int sockfd) {
    send_command(sockfd, "QUIT");
    receive_response(sockfd);
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(1);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd = connect_to_server(hostname);
    receive_response(sockfd);

    ftp_login(sockfd, username, password);
    ftp_list_files(sockfd);
    ftp_download_file(sockfd, "test.txt"); // Downloading a file named test.txt
    ftp_disconnect(sockfd);

    return 0;
}