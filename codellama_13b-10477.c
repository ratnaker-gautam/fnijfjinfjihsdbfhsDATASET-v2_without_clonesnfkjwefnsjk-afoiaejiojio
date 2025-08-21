//Code Llama-13B DATASET v1.0 Category: Website Uptime Monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFLEN 512

struct sockaddr_in addr;
int sock;
char recvBuf[BUFLEN];

void initSocket() {
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
}

void sendRequest() {
    if (connect(sock, (struct sockaddr*) &addr, sizeof(addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    if (send(sock, "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n", 30, 0) < 0) {
        perror("Error sending request");
        exit(1);
    }
}

void receiveResponse() {
    if (recv(sock, recvBuf, BUFLEN, 0) < 0) {
        perror("Error receiving response");
        exit(1);
    }

    printf("%s", recvBuf);
}

int main(int argc, char* argv[]) {
    initSocket();
    sendRequest();
    receiveResponse();
    close(sock);

    return 0;
}