//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "speedtest.net"
#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_RETRIES 3
#define RETRY_DELAY 500

int main() {
    int sockfd, ret, i;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    double start_time, end_time, elapsed_time;
    int bytes_received = 0, total_bytes_received = 0;
    int retries = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        printf("Error connecting to server\n");
        close(sockfd);
        exit(1);
    }

    start_time = time(NULL);

    while (bytes_received < BUFFER_SIZE) {
        ret = read(sockfd, buffer + bytes_received, BUFFER_SIZE - bytes_received);
        if (ret == -1) {
            if (retries < MAX_RETRIES) {
                retries++;
                usleep(RETRY_DELAY * 1000);
                continue;
            } else {
                printf("Error reading from server\n");
                close(sockfd);
                exit(1);
            }
        }
        bytes_received += ret;
        total_bytes_received += ret;
    }

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);

    printf("Total bytes received: %d\n", total_bytes_received);
    printf("Elapsed time: %lf seconds\n", elapsed_time);
    printf("Internet speed: %lf bytes/second\n", (total_bytes_received / elapsed_time));

    close(sockfd);
    return 0;
}