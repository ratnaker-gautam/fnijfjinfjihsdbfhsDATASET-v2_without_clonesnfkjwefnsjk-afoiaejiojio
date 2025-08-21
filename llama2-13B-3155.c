//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 8080

void grateful_server(int sock) {
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr;
    char buffer[1024];

    printf("Grateful Server listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        printf("Connection established with client IP: %s, port: %d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            read(client_sock, buffer, 1024);
            printf("Client message: %s\n", buffer);

            // Process the client message here
            // ...

            write(client_sock, "Thank you for connecting!", 13);
        }
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, 3);

    grateful_server(sock);

    close(sock);
    return 0;
}