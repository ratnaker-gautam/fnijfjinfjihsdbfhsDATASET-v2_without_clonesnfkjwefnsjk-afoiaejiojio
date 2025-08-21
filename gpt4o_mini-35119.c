//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

void handle_signal(int signal) {
    printf("\nTerminating plugin gracefully...\n");
    exit(0);
}

void setup_signal_handler() {
    signal(SIGINT, handle_signal);
}

void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(SERVER_PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", SERVER_PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received request: %s\n", buffer);

        const char *message = "HTTP/1.1 200 OK\n"
                              "Content-Type: text/html\n\n"
                              "<html><body><h1>Page Loaded!</h1>"
                              "<p>Your custom browser plugin has notified you of this event.</p>"
                              "</body></html>";
        send(new_socket, message, strlen(message), 0);
        printf("Response sent to browser!\n");
        close(new_socket);
    }
}

int main() {
    setup_signal_handler();
    start_server();
    return 0;
}