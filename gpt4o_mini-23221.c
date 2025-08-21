//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024
#define PORT 21

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);
}

void list_files(int sockfd) {
    send_command(sockfd, "PASV\r\n");
    // The following line should parse the server's PASV response to get the data port
    // For simplicity, we assume data port is known.
    int data_socket;
    struct sockaddr_in data_addr;
    // Set up data connection here (not shown for brevity)

    send_command(sockfd, "LIST\r\n");
    char buffer[BUFFER_SIZE];
    
    while (recv(data_socket, buffer, sizeof(buffer), 0) > 0) {
        printf("%s", buffer);
    }
    
    close(data_socket);
}

void download_file(int sockfd, const char *filename) {
    send_command(sockfd, "PASV\r\n");
    // Again, parsing of the PASV response can be implemented here.

    int data_socket;
    struct sockaddr_in data_addr;
    // Set up data connection here (not shown for brevity)
    
    char command[BUFFER_SIZE];
    sprintf(command, "RETR %s\r\n", filename);
    send_command(sockfd, command);

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        error("Cannot open file");
    }

    char buffer[BUFFER_SIZE];
    int bytes_read;
    while ((bytes_read = recv(data_socket, buffer, sizeof(buffer), 0)) > 0) {
        fwrite(buffer, 1, bytes_read, file);
    }

    fclose(file);
    close(data_socket);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "your.ftp.server.ip", &server_addr.sin_addr); // Change to your server IP

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
        error("ERROR connecting");

    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("%s", buffer);

    send_command(sockfd, "USER yourusername\r\n"); // Update your username
    send_command(sockfd, "PASS yourpassword\r\n"); // Update your password

    // After logging in, choose what you want to do:
    list_files(sockfd);
    download_file(sockfd, "filename.txt"); // Specify the file you want to download

    send_command(sockfd, "QUIT\r\n");

    close(sockfd);
    return 0;
}