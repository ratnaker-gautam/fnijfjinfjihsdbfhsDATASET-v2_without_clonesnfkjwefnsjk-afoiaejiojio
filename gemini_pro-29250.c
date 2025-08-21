//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

#define MAX_EVENTS 100

// Event types
#define EVT_INFO 1
#define EVT_WARNING 2
#define EVT_ERROR 3

// Event message structure
typedef struct {
    long mtype;          // Message type
    time_t timestamp;    // Event timestamp
    int type;            // Event type
    char message[1024];  // Event message
} event_msg_t;

// Create a message queue
int create_msg_queue() {
    key_t key = ftok(".", 'a');  // Generate a unique key for the message queue
    int msgqid = msgget(key, IPC_CREAT | IPC_EXCL | 0666);  // Create a new message queue
    return msgqid;
}

// Send an event message to the message queue
void send_event(int msgqid, event_msg_t *event) {
    if (msgsnd(msgqid, event, sizeof(event_msg_t), 0) == -1) {
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
}

// Receive an event message from the message queue
event_msg_t *receive_event(int msgqid) {
    event_msg_t *event = (event_msg_t *)malloc(sizeof(event_msg_t));
    if (msgrcv(msgqid, event, sizeof(event_msg_t), 0, 0) == -1) {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }
    return event;
}

// Main function
int main() {
    // Create a message queue
    int msgqid = create_msg_queue();

    // Create an array of event messages
    event_msg_t events[MAX_EVENTS];

    // Initialize the events
    for (int i = 0; i < MAX_EVENTS; i++) {
        events[i].mtype = i + 1;
        events[i].timestamp = time(NULL);
        events[i].type = rand() % 3 + 1;
        snprintf(events[i].message, sizeof(events[i].message), "Event %d: This is a message of type %d", i + 1, events[i].type);
    }

    // Send the event messages to the message queue
    for (int i = 0; i < MAX_EVENTS; i++) {
        send_event(msgqid, &events[i]);
    }

    // Receive the event messages from the message queue
    for (int i = 0; i < MAX_EVENTS; i++) {
        event_msg_t *event = receive_event(msgqid);

        // Print the event message
        printf("%s\n", event->message);

        // Free the event message
        free(event);
    }

    // Remove the message queue
    msgctl(msgqid, IPC_RMID, NULL);

    return 0;
}