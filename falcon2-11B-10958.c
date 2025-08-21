//Falcon2-11B DATASET v1.0 Category: Basic Unix-like Shell ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main()
{
    pid_t pid;
    char command[100];
    int status;
    int i;

    // prompt user for input
    printf("Shell> ");
    fgets(command, sizeof(command), stdin);
    fgets(command, sizeof(command), stdin); // get rid of trailing newline

    // split command into words
    char *words[10];
    int num_words = 0;
    char *token = strtok(command, " \t");
    while (token!= NULL)
    {
        words[num_words] = token;
        num_words++;
        token = strtok(NULL, " \t");
    }
    words[num_words] = NULL;

    // run the command
    pid = fork();
    if (pid == 0) // child
    {
        for (i = 0; i < num_words; i++)
        {
            printf("%s ", words[i]);
        }
        printf("\n");
        execlp(words[0], words[0], (char *)NULL);
    }
    else if (pid > 0) // parent
    {
        // wait for child to finish
        waitpid(pid, &status, 0);
        printf("Child process terminated with status %d\n", status);
    }
    else
    {
        printf("Fork failed\n");
    }

    return 0;
}