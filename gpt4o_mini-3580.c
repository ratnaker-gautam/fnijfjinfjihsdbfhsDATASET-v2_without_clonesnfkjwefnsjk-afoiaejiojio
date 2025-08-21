//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE];
    int valread;

    while(1) {
        memset(buffer, 0, sizeof(buffer));
        valread = read(new_socket, buffer, sizeof(buffer));
        if (valread <= 0) {
            break;
        }
        
        // If the client wants to upload a file
        if (strncmp(buffer, "UPLOAD", 6) == 0) {
            char *filename = buffer + 7;
            int file_size;
            read(new_socket, &file_size, sizeof(int));
            int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                perror("File could not be created");
                continue;
            }

            int total_read = 0, bytes_read;
            while(total_read < file_size) {
                bytes_read = read(new_socket, buffer, sizeof(buffer));
                write(fd, buffer, bytes_read);
                total_read += bytes_read;
            }
            close(fd);
            printf("Received file: %s\n", filename);
        }
        
        // If the client wants to download a file
        else if (strncmp(buffer, "DOWNLOAD", 8) == 0) {
            char *filename = buffer + 9;
            int fd = open(filename, O_RDONLY);
            if(fd < 0) {
                perror("File not found");
                continue;
            }
            int file_size = lseek(fd, 0, SEEK_END);
            lseek(fd, 0, SEEK_SET);
            write(new_socket, &file_size, sizeof(int));

            int total_sent = 0, bytes_sent;
            while(total_sent < file_size) {
                bytes_sent = read(fd, buffer, sizeof(buffer));
                write(new_socket, buffer, bytes_sent);
                total_sent += bytes_sent;
            }
            close(fd);
            printf("Sent file: %s\n", filename);
        }
    }

    close(new_socket);
    printf("Client disconnected\n");
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int address_len = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d\n", PORT);

    while(1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&address_len)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }
        printf("New client connected\n");
        handle_client(new_socket);
    }

    return 0;
}