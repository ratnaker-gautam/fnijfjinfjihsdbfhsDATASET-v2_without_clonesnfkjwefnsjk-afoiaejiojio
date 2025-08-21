//Falcon-180B DATASET v1.0 Category: Firewall ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_CONNECTIONS 1000
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listen_sock = -1, conn_sock = -1;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);
    char ip_str[INET6_ADDRSTRLEN];

    if ((listen_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    if (setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, (char *)&(int){1}, sizeof(int)) == -1) {
        perror("setsockopt");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_sock, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Firewall started on port %d\n", PORT);

    while (1) {
        if ((conn_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &addr_size)) == -1) {
            perror("accept");
            exit(1);
        }

        inet_ntop(AF_INET, &client_addr.sin_addr, ip_str, INET6_ADDRSTRLEN);
        printf("Connection from %s\n", ip_str);

        if (fork() == 0) {
            close(listen_sock);
            execvp("iptables", argv);
            perror("execvp");
            exit(1);
        } else {
            close(conn_sock);
        }
    }

    return 0;
}