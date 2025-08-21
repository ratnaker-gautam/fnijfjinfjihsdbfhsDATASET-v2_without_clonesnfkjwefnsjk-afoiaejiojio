//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: recursive
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>

#define PORT 8080

// Send a message to a socket and recursively call itself to send the rest of the message
void sendMessage(int sock, char *msg, int len) {
    if (len == 0) {
        return;
    }

    // Send the first byte of the message
    int numBytesSent = send(sock, msg, 1, 0);
    if (numBytesSent == -1) {
        // Handle error
        perror("send");
        return;
    }

    // Recursively call sendMessage to send the rest of the message
    sendMessage(sock, msg + 1, len - 1);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        // Handle error
        perror("socket");
        return -1;
    }

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        // Handle error
        perror("connect");
        return -1;
    }

    char *msg = "Hello world!";
    int len = strlen(msg);

    sendMessage(sock, msg, len);

    return 0;
}