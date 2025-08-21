//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct genius_message {
    int type;
    char *data;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        return 1;
    }

    printf("Listening for incoming connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        return 1;
    }

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
        perror("read failed");
        return 1;
    }

    struct genius_message *message = (struct genius_message *)buffer;
    printf("Received message: type = %d, data = %s\n", message->type, message->data);

    // Handle the message here...

    char *response = "Hello, genius!";
    int bytes_written = write(client_sock, response, strlen(response));
    if (bytes_written < 0) {
        perror("write failed");
        return 1;
    }

    close(client_sock);
    return 0;
}