//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_PACKET_LEN 1024

struct client_info {
    int sock;
    char name[MAX_CLIENT_LEN];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    char buffer[MAX_PACKET_LEN];
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    struct client_info client;
    read(client_sock, buffer, MAX_PACKET_LEN);
    sscanf(buffer, "%s", client.name);

    // Puzzle: The client's name is encrypted. Decrypt it!

    char decrypted_name[MAX_CLIENT_LEN];
    for (int i = 0; i < strlen(client.name); i++) {
        decrypted_name[i] = client.name[i] ^ 0x20;
    }

    // Puzzle: The client's name is now in lowercase. Convert it back to uppercase!

    for (int i = 0; i < strlen(decrypted_name); i++) {
        decrypted_name[i] = toupper(decrypted_name[i]);
    }

    write(client_sock, decrypted_name, strlen(decrypted_name));

    close(client_sock);

    return 0;
}