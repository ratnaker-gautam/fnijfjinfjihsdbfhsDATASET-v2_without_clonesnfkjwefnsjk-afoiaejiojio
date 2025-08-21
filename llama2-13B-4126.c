//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_args {
    int sock;
    socklen_t client_len;
    struct sockaddr_in client_addr;
};

void handle_request(int sock, struct server_args *args) {
    char buffer[1024];
    int recv_len = recv(sock, buffer, 1024, 0);
    printf("Client said: %s\n", buffer);

    // Handle the request
    if (strcmp(buffer, "/hello") == 0) {
        send(sock, "Hello, world!", 13, 0);
    } else if (strcmp(buffer, "/funny") == 0) {
        send(sock, "Haha, you're so funny! :D", 15, 0);
    } else {
        send(sock, "I don't understand :(", 11, 0);
    }

    // Close the connection
    close(sock);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        struct server_args args;
        socklen_t client_len = sizeof(args);
        int client_sock = accept(sock, (struct sockaddr *)&args.client_addr, &client_len);

        args.sock = client_sock;
        args.client_len = client_len;

        handle_request(client_sock, &args);
    }

    return 0;
}