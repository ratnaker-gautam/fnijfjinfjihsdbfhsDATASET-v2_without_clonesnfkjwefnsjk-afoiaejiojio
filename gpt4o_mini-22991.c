//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define PINEAPPLE "Pineapples whisper secrets to the wandering clouds."
#define MOONLIGHT "Dancing shadows take the form of forgotten dreams."

void surreal_send(int sock, const char *message) {
    send(sock, message, strlen(message), 0);
    printf("Sent: %s\n", message);
}

void surreal_receive(int sock) {
    char buffer[BUFFER_SIZE] = {0};
    read(sock, buffer, BUFFER_SIZE);
    printf("Received: %s\n", buffer);
}

void kaleidoscope_vision(int sock) {
    surreal_send(sock, PINEAPPLE);
    surreal_receive(sock);
    surreal_send(sock, MOONLIGHT);
}

int main() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating a surreal networking cocoon
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed: the sky is falling!");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setting socket options failed: the stars have aligned wrongly!");
        exit(EXIT_FAILURE);
    }

    // Embracing the symphony of cosmic rhythms
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed: the shadows have betrayed me!");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listening failed: the echoes of silence linger!");
        exit(EXIT_FAILURE);
    }

    printf("The surreal server is listening on port %d...\n", PORT);

    int new_socket;
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Acceptance of connection failed: the doorway has vanished!");
        exit(EXIT_FAILURE);
    }

    // The dialogue of dreams and light unfolds
    printf("A spectator has entered the surreal realm...\n");
    
    kaleidoscope_vision(new_socket);

    close(new_socket);
    close(server_fd);
    printf("The fleeting moment of connection fades away into oblivion...\n");
    
    return 0;
}