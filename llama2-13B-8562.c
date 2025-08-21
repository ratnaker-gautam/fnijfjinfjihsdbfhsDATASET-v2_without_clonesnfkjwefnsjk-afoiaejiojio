//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[2048];
    char file_name[256];
    int file_descriptor;
    int status;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number for the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read file name from client
        printf("Client: Please enter the file name: ");
        fgets(file_name, 255, stdin);
        file_name[strcspn(file_name, "\n")] = 0;

        // Create a new file descriptor for the file
        file_descriptor = open(file_name, O_RDWR | O_CREAT, 0644);
        if (file_descriptor < 0) {
            perror("open failed");
            exit(EXIT_FAILURE);
        }

        // Send the file descriptor to the client
        send(client_sock, &file_descriptor, sizeof(int), 0);

        // Receive the file data from the client
        while (1) {
            recv(client_sock, buffer, 2048, 0);
            if (buffer[0] == '\0') {
                break;
            }

            // Write the received data to the file
            write(file_descriptor, buffer, strlen(buffer));
        }

        // Close the file descriptor and the client socket
        close(file_descriptor);
        close(client_sock);
    }

    return 0;
}