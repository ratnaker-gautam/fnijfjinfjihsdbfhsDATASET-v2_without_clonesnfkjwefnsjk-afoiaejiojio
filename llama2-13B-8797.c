//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    char buffer[1024];

    while (1) {
        recv(client_sock, buffer, 1024, 0);
        int num = atoi(buffer);

        // Scramble the Fibonacci sequence
        int scrambled_seq[] = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89};
        int i, j, temp;
        for (i = 0; i < num; i++) {
            for (j = 0; j < i; j++) {
                temp = scrambled_seq[j];
                scrambled_seq[j] = scrambled_seq[i];
                scrambled_seq[i] = temp;
            }
        }

        // Print the scrambled Fibonacci sequence
        for (i = 0; i < num; i++) {
            printf("%d ", scrambled_seq[i]);
        }
        printf("\n");

        send(client_sock, buffer, 1024, 0);
    }

    close(client_sock);
    return 0;
}