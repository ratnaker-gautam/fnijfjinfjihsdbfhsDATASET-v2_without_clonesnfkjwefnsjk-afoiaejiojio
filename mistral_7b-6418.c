//MISTRAL-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Sherlock Holmes
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PROXY_PORT 8080
#define BUFFER_SIZE 2048

int main(int argc, char *argv[]) {
    int listener_fd, client_fd;
    int new_socket;
    struct sockaddr_in listener_addr, client_addr, server_addr;
    char buffer[BUFFER_SIZE];
    ssize_t read_size;
    char request[BUFFER_SIZE];
    char *target_host, *method, *http_version;

    if (argc != 3) {
        printf("Usage: %s <local_ip> <remote_port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    listener_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listener_fd == -1) {
        perror("Can't create socket");
        exit(EXIT_FAILURE);
    }

    memset(&listener_addr, 0, sizeof(listener_addr));
    listener_addr.sin_family = AF_INET;
    listener_addr.sin_addr.s_addr = inet_addr(argv[1]);
    listener_addr.sin_port = htons(PROXY_PORT);

    if (bind(listener_fd, (struct sockaddr *)&listener_addr, sizeof(listener_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    listen(listener_fd, 1);

    printf("Proxy started on %s:%d\n", inet_ntoa(listener_addr.sin_addr), PROXY_PORT);

    while (1) {
        listen(listener_fd, 1);
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = INADDR_ANY;
        client_addr.sin_port = htons(0);

        new_socket = accept(listener_fd, (struct sockaddr *)&client_addr, NULL);
        if (new_socket < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        read(new_socket, buffer, BUFFER_SIZE);

        // Sherlock Holmes' Thought Process
        // 1. Parse the request to determine target host and method
        target_host = strtok(request, " ");
        strtok(request, " ");
        method = strtok(NULL, " ");
        strtok(NULL, " ");
        http_version = strtok(NULL, "\r");

        // 2. Prepare the response to send back to the client
        snprintf(buffer, BUFFER_SIZE, "HTTP/1.1 200 OK\r\nProxy status: Target reached\r\n");

        // 3. Create a new socket to connect to the target server
        int server_fd = socket(AF_INET, SOCK_STREAM, 0);
        struct sockaddr_in server_addr;

        server_addr.sin_family = AF_INET;
        inet_pton(AF_INET, target_host, &server_addr.sin_addr);
        server_addr.sin_port = htons(atoi(strtok(request, " ")));

        // 4. Connect to the target server and send the request
        connect(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
        write(server_fd, request, strlen(request));

        // 5. Read the response from the target server and send it back to the client
        while ((read_size = recv(server_fd, buffer, BUFFER_SIZE, 0)) > 0) {
            write(new_socket, buffer, read_size);
        }

        // 6. Close all sockets and exit
        close(server_fd);
        close(new_socket);
    }

    close(listener_fd);
    return 0;
}