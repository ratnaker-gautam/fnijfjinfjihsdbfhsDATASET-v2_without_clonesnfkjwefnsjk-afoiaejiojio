//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void print_port_status(int port) {
    if (port == 0) {
        printf("Port %d is closed\n", port);
    } else if (port == 1) {
        printf("Port %d is open and listening\n", port);
    } else {
        printf("Port %d is open but not listening\n", port);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    int result = bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (result < 0) {
        perror("bind failed");
        return 1;
    }

    result = listen(sock, PORT_RANGE);
    if (result < 0) {
        perror("listen failed");
        return 1;
    }

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Connection from %s on port %d\n", client_ip, ntohs(client_addr.sin_port));

        int port = ntohs(client_addr.sin_port);
        print_port_status(port);

        close(client_sock);
    }

    close(sock);
    return 0;
}