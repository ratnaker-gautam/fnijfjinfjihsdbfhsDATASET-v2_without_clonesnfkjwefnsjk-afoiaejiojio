//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: happy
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

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    printf("Listening for incoming connections...\n");

    struct chat_message message;
    while (1) {
        if (accept(sock, (struct sockaddr *)NULL, NULL) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection from client...\n");

        while (read(sock, &message, sizeof(message)) > 0) {
            printf("Received message: %s\n", message.message);

            char *message_copy = malloc(message.length + 1);
            strcpy(message_copy, message.message);

            // Do something with the message...
            // For example, we can print it to the console or
            // forward it to another server.
            printf("Processing message...\n");

            send(sock, message_copy, message.length, 0);
            free(message_copy);
        }
    }

    close(sock);
    return 0;
}