//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 1024
#define MAX_PACKET_SIZE 1024

struct connection {
    int sock;
    struct sockaddr_in client_addr;
    char *client_name;
};

int main(void) {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in listen_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(8080)
    };

    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port 8080...\n");

    while (1) {
        int client_sock = accept(listen_sock, NULL, NULL);
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len);

        char *client_name = inet_ntoa(client_addr.sin_addr);
        printf("Connection from %s\n", client_name);

        // Handle incoming packets here

        // Send a surprise packet back to the client!
        char surprise_packet[] = "SURPRISE!";
        send(client_sock, surprise_packet, strlen(surprise_packet), 0);

        // Close the connection
        close(client_sock);
    }

    return 0;
}