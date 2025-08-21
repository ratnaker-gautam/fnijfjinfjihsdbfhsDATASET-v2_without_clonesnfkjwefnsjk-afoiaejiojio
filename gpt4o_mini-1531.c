//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<!DOCTYPE html><html><head><meta charset='UTF-8'><title>Ruins of Civilization</title></head><body><h1>The Aftermath</h1><p>The land is barren, and the skies are grey. Yet, in the midst of despair, tech persists...</p></body></html>"

void log_request(const char *request) {
    FILE *logfile = fopen("server.log", "a");
    if (logfile) {
        fprintf(logfile, "New request: %s\n", request);
        fclose(logfile);
    } else {
        perror("Could not open log file");
    }
}

int setup_server() {
    int server_fd;
    struct sockaddr_in address;
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    return server_fd;
}

void handle_request(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    read(new_socket, buffer, BUFFER_SIZE - 1);
    log_request(buffer);
    
    // Send HTTP response
    write(new_socket, RESPONSE_TEMPLATE, strlen(RESPONSE_TEMPLATE));
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    server_fd = setup_server();
    printf("Survival Server is running amidst the ruins on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }
        
        handle_request(new_socket);
    }

    close(server_fd);
    return 0;
}