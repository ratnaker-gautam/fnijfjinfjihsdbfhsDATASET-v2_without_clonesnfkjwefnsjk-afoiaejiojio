//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 4096
#define PORT 21

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *command) {
    send(sockfd, command, strlen(command), 0);
    char response[BUFFER_SIZE];
    recv(sockfd, response, sizeof(response), 0);
    printf("%s", response);
}

void upload_file(int sockfd, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Could not open file %s for uploading.\n", filename);
        return;
    }

    // Notification to the server
    send_command(sockfd, "TYPE I\r\n");
    send_command(sockfd, "STOR ");
    send(sockfd, filename, strlen(filename), 0);
    send(sockfd, "\r\n", 2, 0);
    
    // Response Check
    char response[BUFFER_SIZE];
    recv(sockfd, response, sizeof(response), 0);
    
    if (strstr(response, "150")) {
        char buffer[BUFFER_SIZE];
        int bytesRead;
        while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
            send(sockfd, buffer, bytesRead, 0);
        }
        printf("File %s uploaded successfully.\n", filename);
    } else {
        printf("Failed to upload file: %s\n", response);
    }
    
    fclose(file);
}

void download_file(int sockfd, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Could not open file %s for downloading.\n", filename);
        return;
    }

    // Notification to the server
    send_command(sockfd, "RETR ");
    send(sockfd, filename, strlen(filename), 0);
    send(sockfd, "\r\n", 2, 0);
    
    // Response Check
    char response[BUFFER_SIZE];
    recv(sockfd, response, sizeof(response), 0);

    if (strstr(response, "150")) {
        char buffer[BUFFER_SIZE];
        int bytesRead;
        while ((bytesRead = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
            fwrite(buffer, 1, bytesRead, file);
        }
        printf("File %s downloaded successfully.\n", filename);
    } else {
        printf("Failed to download file: %s\n", response);
    }
    
    fclose(file);
}

void list_files(int sockfd) {
    send_command(sockfd, "PASV\r\n");
    // Future implementation for handling the responding data connection can be included here.
    send_command(sockfd, "LIST\r\n");
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <host> <user> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *host = argv[1];
    char *user = argv[2];
    char *password = argv[3];

    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error("ERROR connecting");

    char response[BUFFER_SIZE];
    recv(sockfd, response, sizeof(response), 0);
    printf("%s", response);
    
    char login_command[BUFFER_SIZE];
    snprintf(login_command, sizeof(login_command), "USER %s\r\n", user);
    send_command(sockfd, login_command);
    
    snprintf(login_command, sizeof(login_command), "PASS %s\r\n", password);
    send_command(sockfd, login_command);
    
    list_files(sockfd);
    
    upload_file(sockfd, "upload_example.txt");
    download_file(sockfd, "download_example.txt");

    close(sockfd);
    return 0;
}