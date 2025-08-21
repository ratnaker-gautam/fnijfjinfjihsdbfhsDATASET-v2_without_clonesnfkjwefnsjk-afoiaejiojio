//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct server_info {
    int sock;
    struct sockaddr_in server_addr;
};

void handle_client(int sock) {
    char buffer[1024];
    int recv_len = recv(sock, buffer, 1024, 0);
    if (recv_len < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }
    printf("Client message: %s\n", buffer);

    // Perform some action based on the client message
    if (strstr(buffer, "SHUTDOWN") != NULL) {
        printf("Shutting down the server...\n");
        close(sock);
        exit(EXIT_SUCCESS);
    } else if (strstr(buffer, "REBOOT") != NULL) {
        printf("Rebooting the server...\n");
        system("reboot");
        exit(EXIT_SUCCESS);
    } else {
        printf("Invalid command\n");
    }
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    struct server_info si;
    si.sock = sock;
    si.server_addr = server_addr;

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        handle_client(client_sock);
        close(client_sock);
    }

    return 0;
}