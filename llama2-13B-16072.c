//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENT_LENGTH 1024

int main(int argc, char *argv[]) {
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

    listen(sock, 3);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        char buffer[MAX_CLIENT_LENGTH];
        int bytes_read = read(client_sock, buffer, MAX_CLIENT_LENGTH);
        printf("Client message: %s\n", buffer);

        // Distributed computing part
        int num_workers = 4;
        int worker_socks[num_workers];
        char worker_addrs[num_workers][INET_ADDRSTRLEN];
        int i;

        for (i = 0; i < num_workers; i++) {
            worker_socks[i] = socket(AF_INET, SOCK_STREAM, 0);
            struct sockaddr_in worker_addr = {
                .sin_family = AF_INET,
                .sin_port = htons(PORT + i),
                .sin_addr.s_addr = inet_addr("127.0.0.1")
            };
            if (bind(worker_socks[i], (struct sockaddr *)&worker_addr, sizeof(worker_addr)) < 0) {
                perror("bind failed");
                exit(1);
            }
            listen(worker_socks[i], 1);
            printf("Worker %d listening on port %d\n", i, ntohs(worker_addr.sin_port));

            // Send the message to the worker
            char *message = "Hello, worker!";
            send(client_sock, message, strlen(message), 0);

            // Receive the result from the worker
            char result[MAX_CLIENT_LENGTH];
            recv(worker_socks[i], result, MAX_CLIENT_LENGTH, 0);
            printf("Worker %d said: %s\n", i, result);
        }

        close(client_sock);
    }

    return 0;
}