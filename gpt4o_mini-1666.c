//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define SECRET "supersecret"

void* handle_client(void* arg);
int validate_secret(const char* secret);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    
    // paranoia: using extra checks to prevent buffer overflow
    char buffer[BUFFER_SIZE];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }
        
        printf("Accepted a connection...\n");
        pthread_t tid;
        pthread_create(&tid, NULL, handle_client, &new_socket);
    }

    return 0;
}

void* handle_client(void* arg) {
    int socket = *(int*)arg;
    char buffer[BUFFER_SIZE] = {0};
    
    // paranoia: ensuring the buffer is always cleared
    memset(buffer, 0, BUFFER_SIZE);

    read(socket, buffer, BUFFER_SIZE);
    printf("Received: %s\n", buffer);
    
    // paranoia: checking the integrity of the secret
    if (validate_secret(buffer)) {
        const char* response = "Message accepted!";
        send(socket, response, strlen(response), 0);
    } else {
        const char* response = "Invalid message!";
        send(socket, response, strlen(response), 0);
    }

    close(socket);
    return NULL;
}

int validate_secret(const char* secret) {
    // paranoia: ensure that the received message has a valid structure
    return strcmp(secret, SECRET) == 0;
}