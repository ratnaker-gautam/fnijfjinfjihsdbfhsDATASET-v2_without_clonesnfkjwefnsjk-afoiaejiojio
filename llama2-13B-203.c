//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connect failed");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    while (1) {
        int recv_len = recv(sock, buffer, BUFFER_SIZE, 0);
        if (recv_len < 0) {
            perror("Recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);

        char *message = "Hello, client!";
        send(sock, message, strlen(message), 0);

        char *name = "John Doe";
        send(sock, name, strlen(name), 0);

        char *age = "30";
        send(sock, age, strlen(age), 0);

        char *city = "New York";
        send(sock, city, strlen(city), 0);

        char *message2 = "How are you?";
        send(sock, message2, strlen(message2), 0);
    }

    close(sock);
    return 0;
}