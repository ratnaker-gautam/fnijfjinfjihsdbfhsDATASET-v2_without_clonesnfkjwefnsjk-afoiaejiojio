//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PUZZLE_PORT 4444

struct puzzle_message {
    char type;
    char data[1024];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PUZZLE_PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        return 1;
    }

    char puzzle_message[] = "Welcome to the puzzle! Here's your first clue:";
    struct puzzle_message pm;
    pm.type = 'C';
    strcpy(pm.data, puzzle_message);

    send(sock, &pm, sizeof(pm), 0);

    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    printf("%s\n", buffer);

    char solution[] = "The answer is 42!";
    pm.type = 'S';
    strcpy(pm.data, solution);

    send(sock, &pm, sizeof(pm), 0);

    recv(sock, buffer, 1024, 0);

    printf("%s\n", buffer);

    close(sock);

    return 0;
}