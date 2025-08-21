//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: irregular
#include <stdio.h>  
#include <stdlib.h>  
#include <unistd.h>  
#include <sys/types.h>  
#include <sys/ipc.h>  
#include <sys/msg.h>  
#include <string.h>  

#define MSG_TYPE 1  
#define MAX_MSG_SIZE 128  
#define QUEUE_KEY 1234  

struct message {  
    long msg_type;  
    char text[MAX_MSG_SIZE];  
};  

void producer() {  
    int msgid;  
    struct message msg;  
    msgid = msgget(QUEUE_KEY, 0666 | IPC_CREAT);  
    if (msgid == -1) {  
        perror("msgget failed");  
        exit(1);  
    }  

    for (int i = 0; i < 5; i++) {  
        printf("Producer: Sending message %d\n", i + 1);  
        msg.msg_type = MSG_TYPE;  
        sprintf(msg.text, "Message number %d from producer", i + 1);  
        
        if (msgsnd(msgid, &msg, sizeof(msg.text), 0) == -1) {  
            perror("msgsnd failed");  
            exit(1);  
        }  
        sleep(1);  
    }  
    msgctl(msgid, IPC_RMID, NULL);  
}  

void consumer() {  
    int msgid;  
    struct message msg;  
    msgid = msgget(QUEUE_KEY, 0666 | IPC_CREAT);  
    if (msgid == -1) {  
        perror("msgget failed");  
        exit(1);  
    }  

    for (int i = 0; i < 5; i++) {  
        if (msgrcv(msgid, &msg, sizeof(msg.text), MSG_TYPE, 0) == -1) {  
            perror("msgrcv failed");  
            exit(1);  
        }  
        printf("Consumer: Received %s\n", msg.text);  
    }  
}  

void fork_processes() {
    pid_t pid;
    pid = fork();
    if (pid < 0) { 
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {  
        // This is the child process: Consumer
        consumer();
        exit(0);
    } else {  
        // This is the parent process: Producer
        producer();
        wait(NULL);  
    }
}

int main() {  
    fork_processes();  
    return 0;  
}