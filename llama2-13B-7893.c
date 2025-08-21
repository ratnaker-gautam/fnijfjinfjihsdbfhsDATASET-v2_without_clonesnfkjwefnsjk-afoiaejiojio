//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct chat_message {
    char *message;
    int length;
};

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    listen(sock, 3);

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        client_sock = accept(sock, (struct sockaddr *)&client, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected from IP address %s, port %d...\n",
            inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("Read failed");
            close(client_sock);
            continue;
        }

        printf("Received message: %s\n", buffer);

        char *message = malloc(bytes_read + 1);
        memcpy(message, buffer, bytes_read);
        message[bytes_read] = '\0';

        struct chat_message cm;
        cm.message = message;
        cm.length = bytes_read;

        printf("Sending response...\n");
        write(client_sock, "Hello, client!", 13);

        free(message);
        close(client_sock);
    }

    return 0;
}