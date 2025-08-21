//Falcon-180B DATASET v1.0 Category: Firewall ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAXLINE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Firewall started on port %d\n", PORT);

    while (1) {
        memset(&client_addr, 0, sizeof(client_addr));
        socklen_t client_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
        printf("Connection from %s\n", ip);

        pid_t child_pid = fork();
        if (child_pid == -1) {
            printf("Error forking process\n");
            close(client_socket);
            continue;
        } else if (child_pid == 0) {
            close(listen_socket);
            dup2(client_socket, 0);
            dup2(client_socket, 1);
            dup2(client_socket, 2);
            execlp("firewall_script.sh", "firewall_script.sh", NULL);
            exit(1);
        } else {
            close(client_socket);
            waitpid(child_pid, NULL, 0);
        }
    }

    return 0;
}