//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_USERS 5
#define MAX_MESSAGES 10
#define MESSAGE_LENGTH 256

typedef struct Message {
    char text[MESSAGE_LENGTH];
    int sender_id;
} Message;

typedef struct ChatRoom {
    Message messages[MAX_MESSAGES];
    int message_count;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} ChatRoom;

ChatRoom chat_room;

void *user_thread(void *arg) {
    int user_id = *(int *)arg;
    char input[MESSAGE_LENGTH];
    
    while (1) {
        printf("User %d, enter your message (type 'exit' to quit): ", user_id);
        fgets(input, MESSAGE_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            printf("User %d is exiting the chat.\n", user_id);
            break;
        }

        pthread_mutex_lock(&chat_room.mutex);

        // Check for message capacity
        if (chat_room.message_count < MAX_MESSAGES) {
            Message new_message;
            strcpy(new_message.text, input);
            new_message.sender_id = user_id;

            // Add new message to the chat room
            chat_room.messages[chat_room.message_count] = new_message;
            chat_room.message_count++;

            printf("User %d sent a message: %s\n", user_id, new_message.text);
            pthread_cond_broadcast(&chat_room.cond);
        } else {
            printf("Chat room is full, User %d cannot send message.\n", user_id);
        }

        pthread_mutex_unlock(&chat_room.mutex);
        sleep(1); // Simulate some delay
    }
    
    return NULL;
}

void *receiver_thread(void *arg) {
    int user_id = *(int *)arg;

    while (1) {
        pthread_mutex_lock(&chat_room.mutex);

        // Wait until there are messages to receive
        while (chat_room.message_count == 0) {
            pthread_cond_wait(&chat_room.cond, &chat_room.mutex);
        }

        // Print all messages
        printf("User %d received messages:\n", user_id);
        for (int i = 0; i < chat_room.message_count; i++) {
            printf("User %d: %s\n", chat_room.messages[i].sender_id, chat_room.messages[i].text);
        }

        // Reset message count after displaying
        chat_room.message_count = 0;

        pthread_mutex_unlock(&chat_room.mutex);
        sleep(2); // Simulate time delay for receiving messages
    }

    return NULL;
}

int main() {
    pthread_t users[MAX_USERS];
    pthread_t receiver;
    int user_ids[MAX_USERS];

    // Initialize chat room
    chat_room.message_count = 0;
    pthread_mutex_init(&chat_room.mutex, NULL);
    pthread_cond_init(&chat_room.cond, NULL);

    // Create receiver thread
    int receiver_id = 0;
    pthread_create(&receiver, NULL, receiver_thread, &receiver_id);

    // Create user threads
    for (int i = 0; i < MAX_USERS; i++) {
        user_ids[i] = i + 1; // User IDs from 1 to MAX_USERS
        pthread_create(&users[i], NULL, user_thread, &user_ids[i]);
    }

    // Wait for user threads to finish
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(users[i], NULL);
    }

    // Cleanup
    pthread_cancel(receiver); // Cancel receiver thread
    pthread_mutex_destroy(&chat_room.mutex);
    pthread_cond_destroy(&chat_room.cond);

    printf("Chat application ended.\n");
    return 0;
}