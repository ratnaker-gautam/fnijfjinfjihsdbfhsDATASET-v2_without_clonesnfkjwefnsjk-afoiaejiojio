//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: post-apocalyptic
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>

int main()
{
    int i, j, k, n;
    char str[1000];
    pid_t child_pid;

    printf("\nGreetings, survivor. Enter the number of Fibonacci numbers you wish to generate: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        if ((child_pid = fork()) == 0)
        {
            for (j = 0; j < 100000; j++)
            {
                for (k = 0; k < 50000; k++);
            }

            sprintf(str, "Fibonacci(%d) = %d", i, fib(i));
            printf("%s\n", str);
            fflush(stdout);
            exit(0);
        }
    }

    while ((child_pid = waitpid(-1, NULL, WNOHANG)) > 0);

    printf("\nMay the radiation spare you.\n");

    return 0;
}

int fib(int n)
{
    if (n == 0)
    {
        return 0;
    }
    else if (n == 1)
    {
        return 1;
    }
    else
    {
        return fib(n - 1) + fib(n - 2);
    }
}