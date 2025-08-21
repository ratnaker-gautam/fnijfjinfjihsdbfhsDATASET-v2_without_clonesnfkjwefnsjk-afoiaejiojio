//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    int len = 0;

    // Start by sending a polite message
    strcpy(buffer, "Hello, server!");
    len = strlen(buffer);
    send(sock, buffer, len, 0);

    // Now send increasingly aggressive messages
    for (int i = 1; i <= 10; i++) {
        char *message = "You better listen to me, server!";
        if (i % 2) {
            message = "I am the master, server!";
        }
        len = strlen(message);
        send(sock, message, len, 0);
    }

    // Finally, send a message that should cause the server to disconnect
    char *message = "I am the king of the world, and you will do my bidding!";
    len = strlen(message);
    send(sock, message, len, 0);

    // Close the socket and exit
    close(sock);
    exit(EXIT_SUCCESS);
}