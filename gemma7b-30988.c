//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: careful
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_LOG_SIZE 1024

char log[MAX_LOG_SIZE];

void write_log(char *msg)
{
    int len = strlen(msg);
    if (len + 1 > MAX_LOG_SIZE)
    {
        // Log file full, need to truncate
        FILE *fp = fopen("log.txt", "w");
        fprintf(fp, "%s", log);
        fclose(fp);
        memset(log, 0, MAX_LOG_SIZE);
    }

    strcat(log, msg);
    log[len] = '\n';
}

void check_intrusion(char *filename)
{
    struct stat sb;
    stat(filename, &sb);

    if (sb.st_uid != 0)
    {
        write_log("Unauthorized access attempt: file modified by non-root user!");
    }

    if (sb.st_mtime - sb.st_ctime > 60)
    {
        write_log("Suspicious activity: file modification time differs from creation time by more than 60 minutes!");
    }

    if (sb.st_size > 100000)
    {
        write_log("File size exceeded: potential malware or large file upload!");
    }
}

int main()
{
    check_intrusion("/home/user/Documents/important.doc");
    check_intrusion("/home/user/Downloads/new.exe");

    return 0;
}