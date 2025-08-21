//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void send(char *email);
void receive(char *email);
void delete(char *email);

int main()
{
    send("I am the wind, blowing through your inbox.");
    receive("The sea of emails has swallowed my message.");
    delete("I am the sand, washing away your messages.");

    return 0;
}

void send(char *email)
{
    FILE *fp = fopen("email.txt", "w");
    if (fp == NULL)
    {
        printf("Error: Unable to open file for writing.\n");
        return;
    }

    fprintf(fp, "%s", email);
    fclose(fp);

    printf("Email sent successfully.\n");
}

void receive(char *email)
{
    FILE *fp = fopen("email.txt", "r");
    if (fp == NULL)
    {
        printf("Error: Unable to open file for reading.\n");
        return;
    }

    char buffer[100];
    int bytes_read = fread(buffer, 1, sizeof(buffer), fp);
    fclose(fp);

    printf("Received email: %s\n", buffer);
}

void delete(char *email)
{
    remove("email.txt");

    printf("Email deleted successfully.\n");
}