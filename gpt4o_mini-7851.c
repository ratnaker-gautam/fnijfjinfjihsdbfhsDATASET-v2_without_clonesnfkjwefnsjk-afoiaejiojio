//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 4096
#define FTP_PORT 21

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void connect_to_ftp_server(const char *hostname, int *sockfd) {
    struct sockaddr_in server_addr;

    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        error("Error opening socket");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(FTP_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    if (connect(*sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to FTP server failed");
    }
}

void send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2);
}

void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int n;

    while ((n = read(sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = '\0';
        printf("%s", buffer);
        if (buffer[3] == ' ') break; // Check for status ending
    }
}

void login(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);
    read_response(sockfd);

    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);
    read_response(sockfd);
}

void change_directory(int sockfd, const char *path) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "CWD %s", path);
    send_command(sockfd, command);
    read_response(sockfd);
}

void list_files(int sockfd) {
    char command[BUFFER_SIZE];

    // Set passive mode
    send_command(sockfd, "PASV");
    read_response(sockfd);

    // Assume the port details are captured (this is a bit simplified)
    int passive_data_port = 2121; // Modify as required

    // Now we need to connect to the data port
    int data_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in data_addr;
    
    data_addr.sin_family = AF_INET;
    data_addr.sin_port = htons(passive_data_port);
    data_addr.sin_addr.s_addr = INADDR_ANY; // For simplicity; normally this should be the server address
  
    if (bind(data_sockfd, (struct sockaddr *)&data_addr, sizeof(data_addr)) < 0) {
        error("Error binding data socket");
    }

    if (listen(data_sockfd, 1) < 0) {
        error("Error listening on data socket");
    }

    snprintf(command, sizeof(command), "LIST");
    send_command(sockfd, command);
    read_response(sockfd);

    // Accept the incoming data connection
    int new_sockfd = accept(data_sockfd, NULL, NULL);
    if (new_sockfd < 0) {
        error("Error accepting data connection");
    }

    char buffer[BUFFER_SIZE];
    int n;
    printf("Files:\n");
    while ((n = read(new_sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = '\0';
        printf("%s", buffer);
    }

    close(new_sockfd);
    close(data_sockfd);
}

void quit(int sockfd) {
    send_command(sockfd, "QUIT");
    read_response(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd;
    connect_to_ftp_server(hostname, &sockfd);
    read_response(sockfd);

    login(sockfd, username, password);
    
    // Example: Change directory
    change_directory(sockfd, "/");

    // List files in the current directory
    list_files(sockfd);

    // Quit the session
    quit(sockfd);

    close(sockfd);
    return 0;
}