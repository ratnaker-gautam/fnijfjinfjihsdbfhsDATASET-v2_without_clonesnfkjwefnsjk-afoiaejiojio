//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NUM_BUCKETS 256
#define HASH_FUNCTION(x) ((x >> 5) ^ (x << 2))

typedef struct {
    int count;
    time_t last_seen;
} bucket;

bucket bucket_array[NUM_BUCKETS];

void init_buckets() {
    for (int i = 0; i < NUM_BUCKETS; i++) {
        bucket_array[i].count = 0;
        bucket_array[i].last_seen = 0;
    }
}

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    init_buckets();

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    printf("Listening on port %d...\n", PORT);

    while (1) {
        clilen = sizeof(cli_addr);
        client_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        int bytes_received = recv(client_sockfd, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            close(client_sockfd);
            continue;
        }

        // Process the message here using some spam detection logic
        // This is left as an exercise for the reader

        int hash_value = HASH_FUNCTION(bytes_received);
        bucket *bucket_ptr = &bucket_array[hash_value % NUM_BUCKETS];

        bucket_ptr->count++;
        bucket_ptr->last_seen = time(NULL);

        printf("Message received from %s:%d. Hash: %d, Count: %d\n",
               inet_ntoa(cli_addr.sin_addr), cli_addr.sin_port, hash_value, bucket_ptr->count);

        send(client_sockfd, "Thanks for the message!\n", 17, 0);
        close(client_sockfd);
    }

    return 0;
}