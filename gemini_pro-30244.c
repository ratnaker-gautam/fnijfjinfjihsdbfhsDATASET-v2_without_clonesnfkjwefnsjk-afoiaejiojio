//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: surprised
// Prepare to be amazed by a socket programming extravaganza!

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Behold, the socket wizardry!
int main() {
    // Step into the socket-sphere with a brand-new socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        // Gasp! Socket creation failed.
        perror("Socket creation failed:");
        return 1;
    }

    // Dive into server realm, where connections bloom.
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Approach the mighty server with a connection request.
    int connect_result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (connect_result < 0) {
        // Woe betide! Connection attempt has failed.
        perror("Connection failed:");
        return 1;
    }

    // Unleash a torrent of data upon the server.
    char *message = "Greetings, o wise server! I bring tidings of wonder.";
    int sent_bytes = send(sockfd, message, strlen(message), 0);
    if (sent_bytes < 0) {
        // Alarum! Data transmission has gone awry.
        perror("Send failed:");
        return 1;
    }

    // Await the server's enchanting response.
    char buffer[1024];
    int received_bytes = recv(sockfd, buffer, sizeof(buffer), 0);
    if (received_bytes < 0) {
        // Alas, the server's tongue is tied.
        perror("Receive failed:");
        return 1;
    }

    // Behold, the server's response, a treasure untold!
    printf("Server whispers: %s\n", buffer);

    // Farewell, gentle socket. May your journey be filled with packets and joy.
    close(sockfd);
    return 0;
}