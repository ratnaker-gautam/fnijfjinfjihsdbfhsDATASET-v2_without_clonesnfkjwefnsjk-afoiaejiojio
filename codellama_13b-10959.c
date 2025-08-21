//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: shape shifting
// Shape Shifting Socket Programming Example
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sock, new_sock, valread;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char *hello = "Hello from server";
    char buffer[1024] = {0};

    // Creating socket file descriptor
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Filling server information
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons( 8888 );

    // Bind the socket with the server address
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    printf("bind done\n");

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("listening for incoming connections\n");

    // Accept incoming connections
    if ((new_sock = accept(sock, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    printf("Connection accepted\n");

    // Read data from the client
    valread = read( new_sock, buffer, 1024 );
    printf("Received message: %s\n", buffer);

    // Shape Shifting
    // Replace the first character with 'Z'
    buffer[0] = 'Z';
    // Reverse the string
    int i, j;
    char temp;
    for (i = 0, j = strlen(buffer) - 1; i < j; i++, j--) {
        temp = buffer[i];
        buffer[i] = buffer[j];
        buffer[j] = temp;
    }

    // Send data to the client
    valread = write(new_sock, buffer, strlen(buffer));
    printf("Send message: %s\n", buffer);

    // Close the socket
    close(sock);
    return 0;
}