//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 12345
#define BUFFER_SIZE 1024

void* handleClient(void* socket_desc);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Setting socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options error");
        exit(EXIT_FAILURE);
    }

    // Setting up the address structure for binding
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failure");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen error");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept error");
            continue;
        }
        printf("Connection accepted\n");

        // Create a new thread to handle the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handleClient, (void*)&new_socket) != 0) {
            perror("Could not create thread");
        }
        pthread_detach(thread_id); // Avoid memory leak
    }

    return 0;
}

void* handleClient(void* socket_desc) {
    int sock = *(int*)socket_desc;
    char buffer[BUFFER_SIZE] = {0};
    int valread;

    // Read message from the browser context
    valread = read(sock, buffer, BUFFER_SIZE);
    if(valread > 0) {
        buffer[valread] = '\0';

        // Simulate processing the command (like retrieving the title)
        if (strcmp(buffer, "GET_TITLE") == 0) {
            const char* title = "Example Page Title"; // Normally retrieved from a DOM structure
            send(sock, title, strlen(title), 0);
        } else {
            const char* errorMsg = "Unknown command";
            send(sock, errorMsg, strlen(errorMsg), 0);
        }
    } else {
        perror("Read error");
    }

    close(sock);
    return NULL;
}