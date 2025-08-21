//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define PORT 21
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int connect_to_ftp(const char *ftp_server, int *control_socket) {
    struct sockaddr_in server_addr;

    *control_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (*control_socket < 0) {
        error_handling("Socket creation failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(ftp_server);

    if (connect(*control_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Connection to FTP server failed");
    }

    return 0;
}

void send_command(int socket, const char *command, char *response) {
    write(socket, command, strlen(command));
    write(socket, "\r\n", 2);
    read(socket, response, BUFFER_SIZE);
}

void login(int control_socket, const char *username, const char *password) {
    char response[BUFFER_SIZE];

    send_command(control_socket, "USER ", response);
    send_command(control_socket, username, response);
    printf("Server Response: %s", response);

    send_command(control_socket, "PASS ", response);
    send_command(control_socket, password, response);
    printf("Server Response: %s", response);
}

void list_files(int control_socket) {
    char response[BUFFER_SIZE];

    send_command(control_socket, "PASV", response);
    printf("Server Response: %s", response);

    // Extracting IP and Port from the PASV response is omitted for simplicity.
    // Assuming static values here for illustration purposes.
    const char *data_server_ip = "127.0.0.1"; // Not a real connection.
    const int data_port = 2121;

    // Setting up Data Connection
    int data_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (data_socket < 0) {
        error_handling("Data socket creation failed");
    }

    struct sockaddr_in data_addr;
    memset(&data_addr, 0, sizeof(data_addr));
    data_addr.sin_family = AF_INET;
    data_addr.sin_port = htons(data_port);
    data_addr.sin_addr.s_addr = inet_addr(data_server_ip);

    if (connect(data_socket, (struct sockaddr *)&data_addr, sizeof(data_addr)) < 0) {
        error_handling("Data socket connection failed");
    }

    send_command(control_socket, "LIST", response);
    printf("Server Response: %s", response);

    // Receiving file list
    while (1) {
        memset(response, 0, BUFFER_SIZE);
        ssize_t bytes_received = read(data_socket, response, BUFFER_SIZE);
        if (bytes_received <= 0) break;
        printf("%s", response);
    }

    close(data_socket);
}

void download_file(int control_socket, const char *filename) {
    char response[BUFFER_SIZE];

    send_command(control_socket, "PASV", response);
    printf("Server Response: %s\n", response);

    // Assuming static values here for illustration purposes
    const char *data_server_ip = "127.0.0.1"; // Not a real connection.
    const int data_port = 2121;

    int data_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (data_socket < 0) {
        error_handling("Data socket creation failed");
    }

    struct sockaddr_in data_addr;
    memset(&data_addr, 0, sizeof(data_addr));
    data_addr.sin_family = AF_INET;
    data_addr.sin_port = htons(data_port);
    data_addr.sin_addr.s_addr = inet_addr(data_server_ip);

    if (connect(data_socket, (struct sockaddr *)&data_addr, sizeof(data_addr)) < 0) {
        error_handling("Data socket connection failed");
    }

    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %s", filename);
    send_command(control_socket, command, response);
    printf("Server Response: %s", response);

    int file_fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (file_fd < 0) {
        error_handling("File creation failed");
    }

    while (1) {
        memset(response, 0, BUFFER_SIZE);
        ssize_t bytes_received = read(data_socket, response, BUFFER_SIZE);
        if (bytes_received <= 0) break;
        write(file_fd, response, bytes_received);
    }

    close(file_fd);
    close(data_socket);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <ftp_server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int control_socket;
    connect_to_ftp(argv[1], &control_socket);

    char response[BUFFER_SIZE];
    read(control_socket, response, BUFFER_SIZE);
    printf("Server Response: %s", response);
    
    login(control_socket, argv[2], argv[3]);

    list_files(control_socket);
    download_file(control_socket, "example.txt");

    close(control_socket);
    return 0;
}