//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define SERVERS 4

struct server_info {
    int sock;
    char address[INET_ADDRSTRLEN];
};

int main(int argc, char *argv[]) {
    int sock = 0;
    struct server_info servers[SERVERS];

    // Initialize servers
    for (int i = 0; i < SERVERS; i++) {
        servers[i].sock = socket(AF_INET, SOCK_STREAM, 0);
        inet_pton(AF_INET, "127.0.0.1", &servers[i].address);
        servers[i].address[INET_ADDRSTRLEN - 1] = '\0';
    }

    // Start querying servers
    for (int i = 0; i < SERVERS; i++) {
        if (connect(servers[i].sock, (struct sockaddr *)&servers[i].address, sizeof(servers[i].address)) < 0) {
            perror("connect");
            exit(EXIT_FAILURE);
        }

        // Send query to server
        char query[] = "SELECT * FROM users WHERE age > 25 AND country = 'USA'";
        send(servers[i].sock, query, strlen(query), 0);

        // Receive result from server
        char result[1024];
        recv(servers[i].sock, result, 1024, 0);

        // Print result
        printf("Server %d: %s\n", i, result);
    }

    // Close servers
    for (int i = 0; i < SERVERS; i++) {
        close(servers[i].sock);
    }

    return 0;
}