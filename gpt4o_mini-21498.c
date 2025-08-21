//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUF_SIZE 1024

void start_juliet_server();
void start_romeo_client();

void start_juliet_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUF_SIZE] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Juliet: Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Juliet: Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Define the address for the socket
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Juliet: Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Juliet: Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Juliet waits for her Romeo...\n");

    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))) {
        printf("Juliet: Romeo has arrived!\n");

        // Read message from Romeo
        read(new_socket, buffer, BUF_SIZE);
        printf("Juliet received: %s\n", buffer);

        const char *response = "Oh Romeo, my heart sings for thee!";
        send(new_socket, response, strlen(response), 0);
        printf("Juliet sent: %s\n", response);
        
        close(new_socket);
        printf("Juliet: Farewell to thee, until we meet again!\n");
    }
}

void start_romeo_client() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *message = "What light through yonder window breaks?";
    char buffer[BUF_SIZE] = {0};

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Romeo: Socket creation error \n");
        return;
    }

    // Specify the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\n Romeo: Invalid address/ Address not supported \n");
        return;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\n Romeo: Connection to the server failed \n");
        return;
    }

    // Send message to Juliet
    send(sock, message, strlen(message), 0);
    printf("Romeo sent: %s\n", message);
    
    // Receive reply from Juliet
    read(sock, buffer, BUF_SIZE);
    printf("Romeo received: %s\n", buffer);
    
    close(sock);
    printf("Romeo: The night is dark and full of terrors, but my heart is light.\n");
}

int main() {
    // Forking process to create server and client
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        // Child process - ROMEO
        sleep(1);  // Ensure server starts first
        start_romeo_client();
    } else {
        // Parent process - JULIET
        start_juliet_server();
    }

    return 0;
}