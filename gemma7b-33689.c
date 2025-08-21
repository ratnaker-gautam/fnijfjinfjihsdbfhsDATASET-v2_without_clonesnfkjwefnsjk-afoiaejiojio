//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX 1024

int main()
{
    char msg[MAX], comp_msg[MAX];
    int msg_len, comp_len, i;

    // Get the message from the user
    printf("Enter a message: ");
    fgets(msg, MAX, stdin);

    // Calculate the length of the message
    msg_len = strlen(msg);

    // Compress the message
    comp_len = compress(msg, comp_msg, msg_len);

    // Print the compressed message
    printf("Compressed message: ");
    for (i = 0; i < comp_len; i++)
    {
        printf("%c ", comp_msg[i]);
    }

    printf("\n");

    return 0;
}

int compress(char *msg, char *comp_msg, int msg_len)
{
    int i, comp_len = 0, repeat = 1, current_char = msg[0];

    // Iterate over the message
    for (i = 1; i < msg_len; i++)
    {
        // If the current character is the same as the previous character, increment the repeat count
        if (msg[i] == current_char)
        {
            repeat++;
        }
        // Otherwise, store the character and its repeat count in the compressed message
        else
        {
            comp_msg[comp_len++] = current_char;
            comp_msg[comp_len++] = repeat;
            current_char = msg[i];
            repeat = 1;
        }
    }

    // Store the final character and its repeat count
    comp_msg[comp_len++] = current_char;
    comp_msg[comp_len++] = repeat;

    return comp_len;
}