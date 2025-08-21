//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>

#define MAX 1000
#define PORT 5000
#define SERVER_IP "192.168.1.2"

struct sockaddr_in server_addr, client_addr;
int sock_fd, new_socket, addrlen, valread;
char buffer[MAX];

void error(char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[]) {
    int opt = 1;
    int res;

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (sock_fd < 0)
        error("socket failed");

    if (setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        error("setsockopt");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(PORT);

    res = bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    if (res < 0)
        error("bind failed");

    res = listen(sock_fd, 3);

    if (res < 0)
        error("listen");

    printf("\nServer is listening on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        new_socket = accept(sock_fd, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket < 0)
            error("accept");

        printf("\nNew connection with %s\n", inet_ntoa(client_addr.sin_addr));

        send(new_socket, "PING", strlen("PING"), 0);
        valread = read(new_socket, buffer, MAX);

        if (valread < 0)
            error("read");

        buffer[valread] = '\0';
        printf("\nReceived message from client: %s\n", buffer);

        send(new_socket, "PONG", strlen("PONG"), 0);
        close(new_socket);
    }

    return 0;
}