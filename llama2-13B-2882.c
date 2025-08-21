//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT_RANGE 1024

int main(void) {
    int sock = 0;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buff[1024];
    int port = 0;

    // 👀 Let's scan some ports, yo!
    printf("Scanning ports...\n");

    for (port = 1; port <= PORT_RANGE; port++) {
        // 🎯 Connect to the server, dude!
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Socket failed");
            continue;
        }

        // 📦 Set up the server address
        server.sin_family = AF_INET;
        server.sin_addr.s_addr = INADDR_ANY;
        server.sin_port = htons(port);

        // 🔀 Bind the server, bro!
        if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
            perror("Bind failed");
            close(sock);
            continue;
        }

        // 📣 Listen for connections, homie!
        if (listen(sock, 3) < 0) {
            perror("Listen failed");
            close(sock);
            continue;
        }

        // 👀 Accept a connection, yo!
        if ((client_len = accept(sock, (struct sockaddr *)&client, NULL)) < 0) {
            perror("Accept failed");
            close(sock);
            continue;
        }

        // 📣 Print the connected port, my dude!
        printf("Connected to port %d\n", ntohs(client.sin_port));

        // 💬 Send a message, bro!
        send(sock, "Hello, port scanner!", 13, 0);

        // 📣 Receive a message, homie!
        recv(sock, buff, 1024, 0);

        // 🤣 Print the received message, yo!
        printf("Received message: %s\n", buff);

        // 👋 Close the connection, dude!
        close(sock);
    }

    // 👍 Print the scan results, my bro!
    printf("Port scan complete! Scanned ports: %d\n", port);

    return 0;
}