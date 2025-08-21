//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define CHAT_SERVER_PORT 8080
#define CHAT_ROOM_COUNT 10
#define MAX_MESSAGE_LENGTH 256

struct chat_node {
    int sock;
    char name[100];
    char message[MAX_MESSAGE_LENGTH];
    struct chat_node *next;
};

struct chat_room {
    char name[100];
    struct chat_node *head;
    struct chat_node *tail;
    int num_users;
};

struct chat_server {
    int sock;
    struct chat_room rooms[CHAT_ROOM_COUNT];
    sem_t sem;
};

void init_chat_server(struct chat_server *server) {
    int i;

    server->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server->sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    for (i = 0; i < CHAT_ROOM_COUNT; i++) {
        struct chat_room *room = &server->rooms[i];
        room->name[0] = '\0';
        room->head = room->tail = NULL;
        room->num_users = 0;
    }

    sem_init(&server->sem, 0, CHAT_ROOM_COUNT);
}

void add_user_to_room(struct chat_server *server, int room_id, char *username) {
    struct chat_room *room = &server->rooms[room_id];
    struct chat_node *node = malloc(sizeof(struct chat_node));
    node->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (node->sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    strcpy(node->name, username);
    node->message[0] = '\0';
    node->next = NULL;
    if (room->head == NULL) {
        room->head = node;
        room->tail = node;
    } else {
        room->tail->next = node;
        room->tail = node;
    }
    room->tail->next = NULL;
    room->num_users++;
}

void send_message(struct chat_server *server, int room_id, char *message) {
    struct chat_room *room = &server->rooms[room_id];
    struct chat_node *node = room->head;
    while (node != NULL) {
        send(node->sock, message, strlen(message), 0);
        node = node->next;
    }
}

void process_messages(struct chat_server *server) {
    int i;
    struct chat_room *room;

    for (i = 0; i < CHAT_ROOM_COUNT; i++) {
        room = &server->rooms[i];
        if (room->num_users > 0) {
            struct chat_node *node = room->head;
            while (node != NULL) {
                recv(node->sock, node->message, MAX_MESSAGE_LENGTH, 0);
                node = node->next;
            }
            send_message(server, i, room->name);
        }
    }
}

void* chat_server_thread(void *arg) {
    struct chat_server *server = arg;
    int i;

    for (i = 0; i < CHAT_ROOM_COUNT; i++) {
        struct chat_room *room = &server->rooms[i];
        if (room->num_users > 0) {
            process_messages(server);
        }
    }

    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    struct chat_server server;
    int i;

    init_chat_server(&server);

    for (i = 0; i < CHAT_ROOM_COUNT; i++) {
        add_user_to_room(&server, i, argv[i]);
    }

    pthread_t threads[CHAT_ROOM_COUNT];
    for (i = 0; i < CHAT_ROOM_COUNT; i++) {
        pthread_create(&threads[i], NULL, chat_server_thread, &server);
    }

    listen(server.sock, CHAT_SERVER_PORT);

    return 0;
}