//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    char buffer[1024];

    // Genius-level code starts here!
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Listen for incoming connections
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Listen for incoming connections forever
    if (listen(sock, 3) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("C Firewall listening on port %d...\n", PORT);

    // Accept incoming connections
    sock = accept(sock, NULL, NULL);

    // Read data from client
    read(sock, buffer, 1024);

    // Check if client is evil
    if (strstr(buffer, "root:x:0:0:x:") != NULL) {
        // Block evil client
        char *bad_client = "Bad client blocked!";
        send(sock, bad_client, strlen(bad_client), 0);
        close(sock);
    } else {
        // Allow good client
        char *good_client = "Good client allowed!";
        send(sock, good_client, strlen(good_client), 0);
    }

    close(sock);

    return 0;
}