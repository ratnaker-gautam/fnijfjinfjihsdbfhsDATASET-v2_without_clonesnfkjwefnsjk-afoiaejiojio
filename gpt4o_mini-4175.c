//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define QUEUE_SIZE 5
#define BUFSIZE 1024

void *handle_client(void *socket_desc);
void reverse_string(char *str);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create Socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set Socket Options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Create Address Structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the Socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for Connections
    if (listen(server_fd, QUEUE_SIZE) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("🌀 The server is spinning... 🌪️ Listening on port %d\n", PORT);

    // Accept Loop
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a new thread for each client connection
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket) < 0) {
            perror("Could not create thread");
            return 1;
        }
        // Detach thread to allow it to run independently
        pthread_detach(thread_id);
    }

    return 0;
}

// Function to handle client communication
void *handle_client(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char buffer[BUFSIZE] = {0};
    int valread;

    printf("🌀 A new cosmic connection has emerged! 🌟\n");

    // Communication loop
    while ((valread = read(sock, buffer, BUFSIZE)) > 0) {
        printf("🔮 Received: %s\n", buffer);
        reverse_string(buffer); 
        printf("🌀 Sending back: %s\n", buffer);
        send(sock, buffer, strlen(buffer), 0);
        memset(buffer, 0, BUFSIZE);
    }

    printf("🕳️ Closing the portal... 👋\n");
    close(sock);
    return 0;
}

// Function to reverse a string
void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}