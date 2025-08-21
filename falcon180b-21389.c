//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define SIZE 100

typedef struct{
    long mtype;
    char mtext[SIZE];
} message_t;

int main(){
    int msgid;
    key_t key;
    char *buffer;
    message_t msg;
    int nbytes;

    // generate unique key
    key = ftok(".", 'a');

    // create message queue
    msgid = msgget(key, 0666 | IPC_CREAT);
    if(msgid == -1){
        printf("Error creating message queue.\n");
        exit(1);
    }

    // get input from user
    printf("Enter a message: ");
    fgets(msg.mtext, SIZE, stdin);

    // send message to queue
    if(msgsnd(msgid, &msg, SIZE, 0) == -1){
        printf("Error sending message.\n");
        exit(1);
    }

    // receive message from queue
    if(msgrcv(msgid, &msg, SIZE, 0, 0) == -1){
        printf("Error receiving message.\n");
        exit(1);
    }

    // print received message
    printf("Received message: %s\n", msg.mtext);

    return 0;
}