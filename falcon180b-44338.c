//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define MAX_CONNECTIONS 10
#define MAX_REQUEST_LENGTH 1024

int connections[MAX_CONNECTIONS];
int num_connections = 0;

void *handle_connection(void *arg) {
    int client_socket = *(int *) arg;
    char request[MAX_REQUEST_LENGTH];

    memset(request, 0, MAX_REQUEST_LENGTH);

    while (1) {
        int bytes_received = recv(client_socket, request, MAX_REQUEST_LENGTH, 0);

        if (bytes_received <= 0) {
            break;
        }

        char *method = strtok(request, " ");
        char *uri = strtok(NULL, " ");
        char *version = strtok(NULL, " ");

        if (method == NULL || uri == NULL || version == NULL) {
            continue;
        }

        if (strcmp(method, "GET")!= 0) {
            continue;
        }

        if (strstr(uri, "admin")!= NULL) {
            printf("Possible intrusion detected on connection %d\n", client_socket);
        }
    }

    close(client_socket);
    pthread_exit(NULL);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CONNECTIONS);

    printf("Sherlock Holmes Intrusion Detection System started on port 8080\n");

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket == -1) {
            continue;
        }

        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (connections[i] == 0) {
                connections[i] = client_socket;
                num_connections++;
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, handle_connection, (void *) &client_socket);
                break;
            }
        }
    }

    return 0;
}