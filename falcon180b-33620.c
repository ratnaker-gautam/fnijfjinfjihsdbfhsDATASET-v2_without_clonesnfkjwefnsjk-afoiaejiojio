//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define SIZE 100
#define MAX_CLIENTS 10
#define PORT 8080

struct client_info {
    int sock;
    char name[20];
    int x, y;
    char image[SIZE][SIZE];
};

void draw_image(char image[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", image[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int server_sock, client_sock[MAX_CLIENTS], valread, sd;
    struct sockaddr_in address;
    struct client_info clients[MAX_CLIENTS];
    char buffer[1024];

    memset(clients, 0, sizeof(clients));

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_sock, (struct sockaddr *)&address, sizeof(address));

    listen(server_sock, 3);

    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i].sock = -1;
    }

    while (1) {
        printf("Waiting for clients to connect...\n");
        fflush(stdout);

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sock == -1) {
                memset(&address, 0, sizeof(address));
                address.sin_family = AF_INET;
                address.sin_port = htons(PORT);
                address.sin_addr.s_addr = INADDR_ANY;

                clients[i].sock = accept(server_sock, (struct sockaddr *)&address, sizeof(address));

                printf("Client connected: %s\n", inet_ntoa(address.sin_addr));
                fflush(stdout);

                break;
            }
        }
    }

    while (1) {
        printf("Enter your name: ");
        fgets(buffer, sizeof(buffer), stdin);
        strcpy(clients[0].name, buffer);
        send(clients[0].sock, clients[0].name, strlen(clients[0].name), 0);

        for (int i = 1; i < MAX_CLIENTS; i++) {
            send(clients[i].sock, clients[0].name, strlen(clients[0].name), 0);
        }

        memset(buffer, 0, sizeof(buffer));

        while (fgets(buffer, sizeof(buffer), stdin)!= NULL) {
            strcpy(clients[0].image[clients[0].y][clients[0].x], buffer);
            clients[0].x++;

            if (clients[0].x == SIZE) {
                clients[0].x = 0;
                clients[0].y++;
            }

            if (clients[0].y == SIZE) {
                break;
            }
        }

        for (int i = 1; i < MAX_CLIENTS; i++) {
            send(clients[i].sock, clients[0].image, SIZE * SIZE, 0);
        }

        memset(buffer, 0, sizeof(buffer));
    }

    return 0;
}