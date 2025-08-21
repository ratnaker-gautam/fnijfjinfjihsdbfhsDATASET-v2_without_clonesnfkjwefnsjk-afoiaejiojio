//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include <math.h>

#define MAX 1024
#define PORT 8080
#define SERVER "127.0.0.1"
#define TIME_INTERVAL 1

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sock, newsock, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    double start_time, end_time, total_time;
    int total_bytes_received = 0;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
        error_handling("socket failed");

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);
    serv_addr.sin_port = htons(PORT);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("connect failed");

    printf("Connected to the server\n");

    while (1) {
        memset(buffer, 0, MAX);
        valread = read(sock, buffer, MAX);

        if (valread <= 0)
            break;

        total_bytes_received += valread;

        printf("Received %d bytes from server\n", valread);

        if (strcmp(buffer, "speedtest") == 0) {
            start_time = clock();

            while (1) {
                memset(buffer, 0, MAX);
                valread = read(sock, buffer, MAX);

                if (valread <= 0)
                    break;

                total_bytes_received += valread;

                if (strcmp(buffer, "stop") == 0)
                    break;
            }

            end_time = clock();
            total_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

            printf("Total time taken: %lf seconds\n", total_time);
            printf("Total bytes received: %d\n", total_bytes_received);
            printf("Speed: %lf bytes/second\n", (double)total_bytes_received / total_time);

            close(sock);
            exit(0);
        }
    }

    close(sock);

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}