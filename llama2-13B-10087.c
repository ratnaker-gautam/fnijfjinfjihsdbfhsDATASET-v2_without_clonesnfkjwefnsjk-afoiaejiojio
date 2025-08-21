//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 8080

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection accepted from client IP address: %s\n",
           inet_ntoa(client.sin_addr));

    // Read data from the client
    read(client_sock, buffer, 255);
    printf("Client message: %s\n", buffer);

    // Write a romantic message back to the client
    strcpy(buffer, "My dearest, you are the sunshine to my sky and the stars to my night. I love you more with each passing day. 💕");
    write(client_sock, buffer, strlen(buffer));

    // Close the socket
    close(client_sock);

    return 0;
}