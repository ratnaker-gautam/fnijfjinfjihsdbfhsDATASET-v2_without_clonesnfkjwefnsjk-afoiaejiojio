//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8888
#define BUFFER_SIZE 1024

void print_error_and_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int create_socket(int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        print_error_and_exit("socket creation failed");
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        print_error_and_exit("bind failed");
    }

    if (listen(sockfd, 5) < 0) {
        print_error_and_exit("listen failed");
    }

    return sockfd;
}

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Send welcome message to the client
    write(client_fd, "Welcome to our server, here is some cool info\n", 35);

    // Read data from the client and print it to the console
    do {
        read_size = read(client_fd, buffer, BUFFER_SIZE);
        if (read_size < 0) {
            perror("Error reading from socket");
            break;
        }
        printf("Received data: %s\n", buffer);
        memset(buffer, 0, BUFFER_SIZE);
    } while (read_size > 0);

    close(client_fd);
}

int main() {
    int server_fd = create_socket(PORT);

    printf("Server listening on port %d\n", PORT);

    while (true) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_fd);
    }

    close(server_fd);
    return EXIT_SUCCESS;
}