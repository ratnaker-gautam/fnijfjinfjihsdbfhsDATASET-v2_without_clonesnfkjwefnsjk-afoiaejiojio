//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: mind-bending
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<sys/time.h>
#include<pthread.h>

#define PORT 8888
#define BACKLOG 10
#define MAX_LINE_LEN 1024

int client_socket;
char *message = "Welcome to the Smart Home Light Control System!\n";

void *handle_client(void *arg) {
    char buffer[MAX_LINE_LEN];
    while(1) {
        bzero(buffer, MAX_LINE_LEN);
        int bytes_received = recv(client_socket, buffer, MAX_LINE_LEN, 0);
        if(bytes_received <= 0) {
            break;
        }
        printf("Client message: %s", buffer);
        send(client_socket, message, strlen(message), 0);
    }
    close(client_socket);
    pthread_exit(0);
}

int main() {
    int server_socket;
    struct sockaddr_in server_addr;
    pthread_t thread_id;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if(listen(server_socket, BACKLOG) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while(1) {
        int client_socket = accept(server_socket, NULL, NULL);
        printf("New client connected\n");
        pthread_create(&thread_id, NULL, handle_client, (void*)&client_socket);
    }

    close(server_socket);
    return 0;
}