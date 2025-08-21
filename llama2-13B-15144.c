//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct request {
    char *method;
    char *path;
    char *query_string;
};

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];
    struct request request;

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read the request
        read(client_fd, buffer, 256);
        buffer[256] = '\0';

        // Parse the request
        request.method = strtok(buffer, " ");
        request.path = strtok(NULL, " ");
        request.query_string = strtok(NULL, "?");

        // Handle the request
        if (strcmp(request.method, "GET") == 0) {
            if (strcmp(request.path, "/") == 0) {
                send_file(client_fd, "index.html");
            } else if (strcmp(request.path, "/404") == 0) {
                send_file(client_fd, "404.html");
            } else {
                send_file(client_fd, "not_found.html");
            }
        } else if (strcmp(request.method, "POST") == 0) {
            // Handle POST requests
            printf("Post request received\n");
        } else {
            send_error(client_fd, "Invalid request method");
        }

        // Close the connection
        close(client_fd);
    }

    return 0;
}

void send_file(int fd, char *file_name) {
    char buffer[4096];
    int bytes_sent = 0;

    // Open the file
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        send_error(fd, "File not found");
        return;
    }

    // Read the file
    while (bytes_sent < 4096) {
        int bytes_read = fread(buffer, 1, 4096 - bytes_sent, file);
        if (bytes_read < 1) {
            break;
        }
        send(fd, buffer, bytes_read, 0);
        bytes_sent += bytes_read;
    }

    // Send the file's contents
    send(fd, buffer, bytes_sent, 0);

    // Close the file
    fclose(file);
}

void send_error(int fd, char *message) {
    char buffer[256];

    // Format the error message
    sprintf(buffer, "HTTP/1.1 400 Bad Request\r\nContent-Type: text/plain\r\n\r\n%s", message);

    // Send the error message
    send(fd, buffer, strlen(buffer), 0);
}