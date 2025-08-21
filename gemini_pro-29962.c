//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main() {
    // Let's set the stage for our HTTP adventure!
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed, alas!");
        exit(1);
    }

    // The majestic server beckons us, so let's prepare our journey.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8080);

    // Off we go, valiant HTTP client! Connect to the server's realm.
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection thwarted, our quest is in peril!");
        exit(1);
    }

    // We've reached the server! Let's craft our HTTP request, a symphony of bytes.
    char request[] = "GET / HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n";
    send(sock, request, strlen(request), 0);

    // Prepare to receive the server's response, a treasure trove of knowledge.
    char buffer[BUFFER_SIZE];
    int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("Response retrieval failed, our mission is in jeopardy!");
        exit(1);
    }

    // Let's unveil the server's secrets, the HTTP response in all its glory!
    printf("%s\n", buffer);

    // Our mission is complete, brave HTTP client! Close the connection, leaving behind a legacy of conquest.
    close(sock);

    return 0;
}