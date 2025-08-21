//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MSG_LEN 2048

int main()
{
    char msg[MAX_MSG_LEN];
    int msg_len = 0;
    char filename[256];

    // Get the file name from the user
    printf("Enter the file name: ");
    scanf("%s", filename);

    // Open the file
    FILE *file = fopen(filename, "r");

    // Read the file contents
    while (!feof(file))
    {
        char ch = fgetc(file);
        msg[msg_len++] = ch;
    }

    // Close the file
    fclose(file);

    // Hide the message in the file
    hide_message(msg, msg_len, filename);

    // Print the secret message
    printf("Secret message hidden in the file: %s\n", filename);

    return 0;
}

void hide_message(char *msg, int msg_len, char *filename)
{
    // Calculate the number of hidden messages
    int num_msgs = (msg_len + MAX_MSG_LEN - 1) / MAX_MSG_LEN;

    // Create a new file to store the hidden messages
    FILE *file = fopen(filename, "w");

    // Write the hidden messages to the file
    for (int i = 0; i < num_msgs; i++)
    {
        int offset = i * MAX_MSG_LEN;
        int msg_len_this_msg = msg_len - offset;
        fwrite(msg + offset, 1, msg_len_this_msg, file);
    }

    // Close the file
    fclose(file);
}