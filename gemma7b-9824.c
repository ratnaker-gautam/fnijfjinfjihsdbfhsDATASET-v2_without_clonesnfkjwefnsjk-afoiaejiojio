//Gemma-7B DATASET v1.0 Category: System administration ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

main()
{
    FILE *fp;
    int i, n, m, fd, pid, sockfd, *pp;
    char buf[1024], cmd[128], hostname[64];

    fp = fopen("/etc/passwd", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    n = 0;
    while (fgets(buf, 1024, fp) != NULL)
    {
        n++;
    }

    fclose(fp);

    m = 0;
    for (i = 0; i < n; i++)
    {
        if (buf[i] == ':')
        {
            m++;
        }
    }

    pp = (int *)malloc(m * sizeof(int));
    if (pp == NULL)
    {
        perror("Error allocating memory");
        exit(1);
    }

    m = 0;
    for (i = 0; i < n; i++)
    {
        if (buf[i] == ':')
        {
            pp[m++] = i;
        }
    }

    printf("The number of users is: %d\n", n);
    printf("The number of users with passwords is: %d\n", m);

    return 0;
}