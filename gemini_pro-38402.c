//GEMINI-pro DATASET v1.0 Category: Networking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Wait, what? I can create a socket with just one line?
int main() {
    // Hold on a second, I'm creating a socket now!
    int socketfd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketfd == -1) {
        // Oops, something went wrong.
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // Did someone say server address?
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // I'm connecting to a server right now! Isn't it amazing?
    if (connect(socketfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        // Oh no, the connection failed!
        perror("Connection failed");
        close(socketfd);
        return EXIT_FAILURE;
    }

    // Hold your horses, there's more!
    char *message = "Hello from the client!";

    // Sending the message to the server? How cool is that!
    int sent_bytes = send(socketfd, message, strlen(message), 0);
    if (sent_bytes == -1) {
        // Oops, sending failed.
        perror("Send failed");
        close(socketfd);
        return EXIT_FAILURE;
    }

    // Receiving response from the server? Oh boy, I'm all ears!
    char buffer[1024] = {0};
    int received_bytes = recv(socketfd, buffer, sizeof(buffer), 0);
    if (received_bytes == -1) {
        // Oops, receiving failed.
        perror("Receive failed");
        close(socketfd);
        return EXIT_FAILURE;
    }

    // What did the server say? Let me see.
    printf("Server response: %s\n", buffer);

    // Time to say goodbye, server.
    close(socketfd);

    return EXIT_SUCCESS;
}