//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct chat_message {
    char *message;
    size_t length;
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

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        struct chat_message message;
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        printf("New client connected...\n");

        while (1) {
            char buffer[1024];
            int bytes_read = read(client_sock, buffer, 1024);
            if (bytes_read < 0) {
                perror("read failed");
                break;
            }

            message.message = buffer;
            message.length = bytes_read;

            printf("Received message: %s\n", message.message);

            // Process the message here
            // ...

            send(client_sock, "Hello, client!", 12, 0);
        }

        close(client_sock);
    }

    close(sock);

    return 0;
}