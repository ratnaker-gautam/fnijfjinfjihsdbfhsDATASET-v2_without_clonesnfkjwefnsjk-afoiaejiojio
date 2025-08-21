//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: creative
// Enter the enchanting realm of Interprocess Communication!

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>

// Meet our enchanting messenger, the Message
typedef struct {
  long mtype;   // Messenger's magical ID
  char mtext[256];  // Secrets whispered through the realm
} Message;

int main() {
  // The King's decree: Create a royal channel
  key_t key = ftok("kingdom.ipc", 'R');  // Royal decree: Create a secret key
  int msgqid = msgget(key, IPC_CREAT | IPC_EXCL | 0666);  // Forge the royal channel
  if (msgqid == -1) {  // Uh-oh, something went wrong
    perror("Alas, the channel creation decree failed!");
    exit(EXIT_FAILURE);
  }

  // Enter the Wizard's tower of messages
  Message message;  // The wizard's message
  message.mtype = 1;  // Wizard's unique ID
  strcpy(message.mtext, "Abracadabra, Interprocess!");  // The wizard's magical words

  // Dispatch the wizard's message on its enchanted journey
  int send_status = msgsnd(msgqid, &message, sizeof(message) - sizeof(long), IPC_NOWAIT);  // Send the message with haste
  if (send_status == -1) {  // Alas, the message failed to be dispatched
    perror("Oh dear, the message was lost in the void!");
    exit(EXIT_FAILURE);
  }

  // Now, let's listen for the witch's enchanting messages
  while (1) {
    // Receive the witch's messages with open ears
    Message received_message;
    int receive_status = msgrcv(msgqid, &received_message, sizeof(received_message) - sizeof(long), 2, IPC_NOWAIT);  // Waiting for the witch's words
    if (receive_status == -1) {  // The silence of the void
      perror("The channel whispers of emptiness.");
      break;
    }

    // The witch's secrets have been revealed!
    printf("Behold, the witch's incantation: %s\n", received_message.mtext);
  }

  // The Interprocess Communication Dance is complete. Farewell!
  return EXIT_SUCCESS;
}