//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8888

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
        perror("Read failed");
        exit(1);
    }

    // Parse the received message
    char *message = strtok(buffer, " ");
    int num1 = atoi(message);
    message = strtok(NULL, " ");
    int num2 = atoi(message);
    message = strtok(NULL, " ");
    int sum = atoi(message);

    // Evaluate the expression
    int result = num1 + num2;

    // Send the result back to the client
    char result_str[20];
    sprintf(result_str, "%d", result);
    send(client_sock, result_str, strlen(result_str), 0);

    close(client_sock);
    return 0;
}