//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct message {
    char *data;
    size_t len;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    char buffer[1024];
    struct message msg = {
        .data = buffer,
        .len = 1024
    };

    // Send a message to the server
    send(sock, "Hello, server!", 13, 0);

    // Receive a message from the server
    recv(sock, buffer, 1024, 0);

    // Print the received message
    printf("%s", buffer);

    // Send another message to the server
    msg.data = "How are you?";
    msg.len = strlen(msg.data);
    send(sock, &msg, sizeof(msg), 0);

    // Receive another message from the server
    recv(sock, buffer, 1024, 0);

    // Print the received message
    printf("%s", buffer);

    close(sock);
    return 0;
}