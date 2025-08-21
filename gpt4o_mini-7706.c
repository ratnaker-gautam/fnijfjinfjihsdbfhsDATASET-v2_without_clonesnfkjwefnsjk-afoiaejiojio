//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: funny
// Dog Bark Chat Application

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Dog server that barks
void start_dog_bark_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Woof! Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Woof! Set sock opt failed");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Woof! Bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(server_fd, 3) < 0) {
        perror("Woof! Listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Dog Bark Server is wagging its tail on port %d!\n", PORT);

    // Accepting client connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Woof! Accept failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Zeroing the buffer before reading
        memset(buffer, 0, sizeof(buffer));
        read(new_socket, buffer, sizeof(buffer));
        
        if (strcmp(buffer, "exit") == 0) {
            printf("Woof! The master says goodbye! Dog Server shutting down...\n");
            break;
        }

        printf("Dog Server got a message: '%s'\n", buffer);
        printf("Dog Server barks response: Woof! Woof!\n");
        send(new_socket, "Woof! Woof!", strlen("Woof! Woof!"), 0);
    }
    close(new_socket);
    close(server_fd);
}

// Dog owner client that sends messages
void start_dog_owner_client() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    
    // Creating socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Woof! Socket creation error \n");
        return;
    }
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("Woof! Invalid address/ Address not supported \n");
        return;
    }

    // Connecting to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Woof! Connection Failed \n");
        return;
    }

    while (1) {
        printf("Dog owner: Type a message to your dog (or type 'exit'): ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
        
        send(sock, buffer, strlen(buffer), 0);
        
        if (strcmp(buffer, "exit") == 0) {
            printf("Dog owner is leaving the park. Bye bye!\n");
            break;
        }

        // Reading the bark response
        memset(buffer, 0, sizeof(buffer));
        read(sock, buffer, sizeof(buffer));
        printf("Dog owner got a response: '%s'\n", buffer);
    }

    close(sock);
}

int main() {
    printf("Welcome to the waggiest chat application ever! 🐾\n");
    
    if (fork() == 0) {
        start_dog_bark_server();
    } else {
        sleep(1); // Give server a second to set up
        start_dog_owner_client();
    }

    return 0;
}