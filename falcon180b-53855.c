//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: recursive
#include<stdio.h>
#include<stdlib.h>
#include<sys/time.h>
#include<unistd.h>
#include<string.h>
#include<ctype.h>
#include<sys/resource.h>
#include<sys/wait.h>
#include<sys/stat.h>
#include<fcntl.h>

#define BUFF 1024

int main()
{
    FILE *fp;
    char buff[BUFF];
    char *p;
    struct rusage usage;
    int status;

    if((fp=fopen("/proc/self/stat","r"))==NULL)
    {
        printf("Error: Failed to open file\n");
        exit(1);
    }
    else
    {
        while(fgets(buff,BUFF,fp)!=NULL)
        {
            p=strtok(buff," ");
            while(p!=NULL)
            {
                if(p[0]=='%')
                {
                    if(p[1]=='u')
                    {
                        printf("CPU Usage: %d%%\n",p[2]-'0');
                    }
                    else if(p[1]=='s')
                    {
                        printf("Memory Usage: %d KB\n",p[2]-'0');
                    }
                }
                p=strtok(NULL," ");
            }
        }
        fclose(fp);
    }

    return 0;
}