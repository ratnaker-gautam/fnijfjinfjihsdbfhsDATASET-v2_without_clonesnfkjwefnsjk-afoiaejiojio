//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void gentle_reminder(int sock, char *message) {
    send(sock, message, strlen(message), 0);
}

void listen_for_hearts(int server_fd) {
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *response = "Your love is echoed back to you!\n";

    while (1) {
        int new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }

        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received love note: %s", buffer);
        gentle_reminder(new_socket, response);
        close(new_socket);
    }
}

void send_love_note_to_server(char *address) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *love_message = "Oh, dear! I cherish you more than words can say!\n";

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Love couldn't find a way to connect :(\n");
        return;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, address, &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address, love could not find the path!\n");
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection to your heart failed...\n");
        return;
    }

    gentle_reminder(sock, love_message);
    close(sock);
}

int create_love_server() {
    int server_fd;
    struct sockaddr_in address;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Love couldn't establish a connection!");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed, love must wait.");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listening failed, waiting in vain...");
        exit(EXIT_FAILURE);
    }

    printf("Love Server is waiting for connections...\n");
    listen_for_hearts(server_fd);

    return 0;
}

int main(int argc, char **argv) {
    if (argc == 1) {
        // Start the server
        create_love_server();
    } else if (argc == 2) {
        // Send a love note to the server
        send_love_note_to_server(argv[1]);
    } else {
        printf("Usage: %s [IP address to send love]\n", argv[0]);
        printf("Or just run the program without arguments to start the Love Server.\n");
    }

    return 0;
}