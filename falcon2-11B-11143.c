//Falcon2-11B DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024
#define PORT 12345
#define MAX_CLIENTS 5

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        printf("Usage: %s <host>\n", argv[0]);
        exit(1);
    }

    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    int opt = 1;
    int yes = 1;
    int max_clients = MAX_CLIENTS;

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEPORT, &yes, sizeof(int)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, max_clients) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Listening for connections...\n");

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *) &cli_addr, &clilen);

        if (conn_fd < 0) {
            perror("accept");
            exit(1);
        }

        printf("New connection from %s.\n", inet_ntoa(cli_addr.sin_addr));

        char buffer[MAX_BUFFER_SIZE];

        while (1) {
            if (recv(conn_fd, buffer, MAX_BUFFER_SIZE, 0) < 0) {
                perror("recv");
                exit(1);
            }

            printf("Client: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                close(conn_fd);
                break;
            }

            if (send(conn_fd, "OK\n", strlen("OK\n"), 0) < 0) {
                perror("send");
                exit(1);
            }

            if (strcmp(buffer, "schedule") == 0) {
                printf("Enter appointment details:\n");
                fgets(buffer, MAX_BUFFER_SIZE, stdin);
                if (send(conn_fd, buffer, strlen(buffer), 0) < 0) {
                    perror("send");
                    exit(1);
                }
            }
        }
    }

    close(listen_fd);
    return 0;
}