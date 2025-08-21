//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <limits.h>

#define MAX_CLIENTS 10
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t addr_size;
    int opt = 1;
    int client_count = 0;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port %d\n", SERVER_PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        if (client_count >= MAX_CLIENTS) {
            send(client_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(client_socket);
            continue;
        }

        client_count++;
        send(client_socket, "Welcome to the Internet Speed Test!\n", strlen("Welcome to the Internet Speed Test!\n"), 0);
        send(client_socket, "Please wait while we test your connection...\n", strlen("Please wait while we test your connection...\n"), 0);

        clock_t start_time, end_time;
        double cpu_time_used;
        FILE *fp;
        char command[100];
        sprintf(command, "iperf -c %s -t 10 -P 1", inet_ntoa(client_addr.sin_addr));
        system(command);

        if ((fp = fopen("iperf.log", "r"))!= NULL) {
            fscanf(fp, "%.*s", buffer);
            send(client_socket, buffer, strlen(buffer), 0);
        }

        fclose(fp);
        close(client_socket);
        client_count--;
    }

    return 0;
}