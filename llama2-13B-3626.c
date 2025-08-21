//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <unistd.h>

#define PORT 8080

struct client_t {
    int sock;
    char name[50];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 5);

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        struct client_t client;
        socklen_t client_len = sizeof(client);
        int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);

        printf("New client connected: %s\n", client.name);

        // Asynchronous communication
        int status = fork();
        if (status == 0) {
            // Child process
            char message[100];
            read(client_sock, message, 100);
            printf("Received message from client: %s\n", message);
            sleep(1);
            send(client_sock, "Hello, client!", 12, 0);
        } else {
            // Parent process
            while (1) {
                char message[100];
                read(client_sock, message, 100);
                printf("Received message from client: %s\n", message);
                sleep(1);
                send(client_sock, "Hello, client!", 12, 0);
            }
        }
    }

    close(sock);
    return 0;
}