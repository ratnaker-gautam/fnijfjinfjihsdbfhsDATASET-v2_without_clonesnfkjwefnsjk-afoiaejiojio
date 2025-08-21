//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 8080

struct sockaddr_in server_addr;
int sock;

void error_handling(char* message) {
    perror(message);
    exit(1);
}

void* receive_data(void* socket) {
    char buffer[BUFFER_SIZE];
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        if(bytes_received <= 0) {
            printf("Connection closed by server.\n");
            exit(0);
        }
        printf("%s", buffer);
    }
}

int main() {
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock == -1)
        error_handling("socket failed");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if(connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
        error_handling("connect failed");

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, receive_data, (void*)sock);

    char send_buffer[BUFFER_SIZE];
    while(1) {
        fgets(send_buffer, BUFFER_SIZE, stdin);
        send(sock, send_buffer, strlen(send_buffer), 0);
    }

    close(sock);
    return 0;
}