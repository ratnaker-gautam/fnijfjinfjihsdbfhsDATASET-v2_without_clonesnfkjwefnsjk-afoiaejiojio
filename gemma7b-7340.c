//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>

#define IPC_KEY 1234
#define MSG_MAX 1024

int main()
{
    int msg_id;
    char msg_buf[MSG_MAX];
    struct msg_st {
        long mtype;
        char mdata[MSG_MAX];
    } msg_data;

    // Secure the IPC key
    msg_id = msgget(IPC_KEY, IPC_CREAT | IPC_EXCL);
    if (msg_id == -1)
    {
        perror("Error obtaining message queue");
        exit(1);
    }

    // Listen for suspicious activity
    while (1)
    {
        // Receive a message
        msgrcv(msg_id, msg_buf, MSG_MAX, 0, NULL);

        // Analyze the message content
        if (strcmp(msg_buf, "MALICIOUS_ACTIVITY") == 0)
        {
            // Trigger an alarm
            system("alarm -a");

            // Log the suspicious activity
            FILE *log_file = fopen("suspicious_activity.log", "a");
            fprintf(log_file, "Time: %s, Message: %s\n", time(NULL), msg_buf);
            fclose(log_file);

            // Send a warning message back
            msg_data.mtype = 1;
            strcpy(msg_data.mdata, "WARNING: Suspicious activity detected");
            msgsnd(msg_id, &msg_data, sizeof(msg_data), 0);
        }
    }

    return 0;
}