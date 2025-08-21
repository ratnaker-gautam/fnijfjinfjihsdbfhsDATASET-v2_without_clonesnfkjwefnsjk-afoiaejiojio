//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NUM_BUCKETS 10

typedef struct {
    char str[BUFFER_SIZE];
    int count;
} Bucket;

typedef struct {
    int port;
    struct sockaddr_in server_addr;
    int sock;
} Socket;

Socket spam_socket;
Bucket message_buckets[NUM_BUCKETS];
bool is_spam[NUM_BUCKETS] = {false};

void init() {
    memset(message_buckets, 0, sizeof(Bucket) * NUM_BUCKETS);
    spam_socket.port = PORT;
    spam_socket.sock = socket(AF_INET, SOCK_DGRAM, 0);

    spam_socket.server_addr.sin_family = AF_INET;
    spam_socket.server_addr.sin_port = htons(spam_socket.port);
    spam_socket.server_addr.sin_addr.s_addr = INADDR_ANY;
}

void broadcast(char* message) {
    sendto(spam_socket.sock, message, strlen(message), 0, (struct sockaddr*) &spam_socket.server_addr, sizeof(spam_socket.server_addr));
}

int hash_func(char* message) {
    int hash = 0;
    for (int i = 0; message[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + message[i];
    }
    return hash % NUM_BUCKETS;
}

void add_message_to_bucket(char* message) {
    int index = hash_func(message);
    strcpy(message_buckets[index].str, message);
    message_buckets[index].count++;
}

bool check_for_spam(char* message) {
    int index = hash_func(message);
    if (is_spam[index]) {
        return true;
    }

    if (message_buckets[index].count > 10) {
        is_spam[index] = true;
        broadcast(message_buckets[index].str);
        return true;
    }

    add_message_to_bucket(message);
    return false;
}

int main(int argc, char const *argv[]) {
    init();

    while (true) {
        char buffer[BUFFER_SIZE];
        ssize_t n = recvfrom(spam_socket.sock, buffer, BUFFER_SIZE, 0, NULL, NULL);

        if (n > 0) {
            if (check_for_spam(buffer)) {
                printf("Spam detected: %s\n", buffer);
            }
        }
    }

    close(spam_socket.sock);
    return 0;
}