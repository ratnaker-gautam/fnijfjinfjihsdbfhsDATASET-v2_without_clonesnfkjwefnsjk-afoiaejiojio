//GPT-4o-mini DATASET v1.0 Category: File Backup System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> 
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void backup_file(int new_socket) {
    char buffer[BUFFER_SIZE];
    int bytesRead;
    
    FILE *fp;
    const char *filename = "backup_file.txt";

    // Open file to write the received data
    fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("File cannot be opened");
        exit(EXIT_FAILURE);
    }

    // Receive data from client and write to file
    while ((bytesRead = read(new_socket, buffer, sizeof(buffer))) > 0) {
        fwrite(buffer, sizeof(char), bytesRead, fp);
    }

    printf("Backup successful! File saved as %s\n", filename);
    fclose(fp);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Configure the socket
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Set address and port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        
        // Handle the file backup operation
        backup_file(new_socket);
        
        close(new_socket);
    }

    close(server_fd);
    return 0;
}