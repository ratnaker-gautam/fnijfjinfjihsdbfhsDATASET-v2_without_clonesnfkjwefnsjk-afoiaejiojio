//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: safe
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_CONN 1024
#define MAX_PACKET_LEN 1024

struct connection {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[64];
};

int main(int argc, char *argv[]) {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(listen_sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening on port %d...\n", ntohs(server_addr.sin_port));

    while (1) {
        int client_sock = accept(listen_sock, NULL, NULL);
        if (client_sock == -1) {
            perror("accept failed");
            continue;
        }

        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);

        char client_name[64];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_name, sizeof(client_name));

        printf("Connection from %s (%d.%d.%d.%d:%d)\n", client_name,
               ntohs(client_addr.sin_port),
               client_addr.sin_family);

        // Handle incoming data here

        close(client_sock);
    }

    return 0;
}