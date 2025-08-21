//GPT-4o-mini DATASET v1.0 Category: Building a FTP Client ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 21
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 5

void handle_client(int client_socket);
void send_response(int socket, const char *response);
void list_files(int socket);
void upload_file(int socket);
void download_file(int socket);

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("FTP Server is running on port %d...\n", PORT);

    while (1) {
        // Accept client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle client in a separate function
        handle_client(client_socket);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    send_response(client_socket, "220 Welcome to the FTP server.\n");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0) {
            break;
        }

        buffer[bytes_received] = '\0';
        printf("Received command: %s", buffer);

        if (strncmp(buffer, "LIST", 4) == 0) {
            list_files(client_socket);
        } else if (strncmp(buffer, "UPLOAD", 6) == 0) {
            upload_file(client_socket);
        } else if (strncmp(buffer, "DOWNLOAD", 8) == 0) {
            download_file(client_socket);
        } else if (strncmp(buffer, "QUIT", 4) == 0) {
            send_response(client_socket, "221 Goodbye.\n");
            break;
        } else {
            send_response(client_socket, "502 Command not implemented.\n");
        }
    }
}

void send_response(int socket, const char *response) {
    send(socket, response, strlen(response), 0);
}

void list_files(int socket) {
    // Simulate listing files
    const char *files = "file1.txt\nfile2.txt\nfile3.txt\n";
    send_response(socket, files);
}

void upload_file(int socket) {
    // Here we would write code to handle file uploads
    send_response(socket, "100 OK: Upload functionality not implemented.\n");
}

void download_file(int socket) {
    // Here we would write code to handle file downloads
    send_response(socket, "100 OK: Download functionality not implemented.\n");
}