//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 1024

void die(char *s) {
    perror(s);
    exit(0);
}

int main(int argc, char *argv[]) {
    int listen_sock, client_sock, addrlen, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if(listen_sock == -1)
        die("socket failed");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if(bind(listen_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
        die("bind failed");

    if(listen(listen_sock, 5) < 0)
        die("listen");

    printf("Server listening on port %d\n", PORT);

    while(1) {
        addrlen = sizeof(client_addr);
        new_socket = accept(listen_sock, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);
        if(new_socket < 0)
            die("accept");

        printf("New client connected\n");

        while(1) {
            bzero(buffer, sizeof(buffer));
            if(recv(new_socket, buffer, MAX, 0) <= 0) {
                printf("Client disconnected\n");
                close(new_socket);
                break;
            }

            printf("Received message: %s", buffer);

            if(send(new_socket, buffer, strlen(buffer), 0) < 0)
                die("send");
        }
    }

    return 0;
}