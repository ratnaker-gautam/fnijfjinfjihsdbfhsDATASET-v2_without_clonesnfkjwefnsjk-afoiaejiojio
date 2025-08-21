//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <strings.h>
#include <sys/wait.h>

#define MAX_BUFFER 256

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(5000);
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_fd, 3);
    opt = 1;
    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&valread);
        if (new_socket < 0) {
            printf("Error in accept()\n");
            continue;
        }
        printf("Got connection from: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        char buffer[MAX_BUFFER];
        while ((valread = recv(new_socket, buffer, MAX_BUFFER, 0)) > 0) {
            if (valread == 0) {
                printf("Connection closed by client\n");
                break;
            }
            printf("Received: %s\n", buffer);
            if (strcmp(buffer, "exit") == 0) {
                printf("Client requested exit\n");
                close(new_socket);
                break;
            }
            send(new_socket, buffer, strlen(buffer), 0);
        }
        printf("Closing connection with client\n");
        close(new_socket);
    }
    close(server_fd);
    return 0;
}