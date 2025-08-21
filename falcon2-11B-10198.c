//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

void* handle_client(void* arg) {
    int client_socket = *(int*) arg;
    char buffer[1024];
    char *host, *port;
    int client_addrlen;
    int bytes_read;

    while (1) {
        bytes_read = read(client_socket, buffer, 1024);
        if (bytes_read < 0) {
            perror("read error");
            break;
        }
        printf("Received: %s\n", buffer);

        host = gethostbyname("127.0.0.1");
        if (host == NULL) {
            perror("gethostbyname");
            break;
        }
        port = "8080";
        client_addrlen = sizeof(struct sockaddr_in);

        bytes_read = write(client_socket, buffer, 1024);
        if (bytes_read < 0) {
            perror("write error");
            break;
        }
        close(client_socket);
    }

    return NULL;
}

int main() {
    int server_socket;
    int client_socket;
    struct sockaddr_in client_addr;
    socklen_t client_addrlen;
    int opt = 1;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket error");
        exit(1);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));

    listen(server_socket, 5);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_addrlen);
        if (client_socket < 0) {
            perror("accept error");
            continue;
        }

        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void *) &client_socket);
    }

    return 0;
}