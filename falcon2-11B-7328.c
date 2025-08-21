//Falcon2-11B DATASET v1.0 Category: Disk space analyzer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>

void print_usage(const char *progname)
{
    printf("%s: [options] [directory]\n", progname);
    printf("Analyze disk space usage for a directory.\n");
    printf("Options:\n");
    printf("  -h, --help            display this help and exit\n");
    printf("  -v, --verbose         display more information\n");
}

int main(int argc, char *argv[])
{
    int verbose = 0;
    int c;

    while ((c = getopt(argc, argv, "vh?"))!= -1)
    {
        switch (c)
        {
            case 'v':
                verbose++;
                break;
            case 'h':
            case '?':
                print_usage(argv[0]);
                exit(0);
        }
    }

    if (optind < argc)
    {
        if (verbose)
            printf("Directory: %s\n", argv[optind]);

        DIR *dir;
        struct dirent *ent;

        if ((dir = opendir(argv[optind])) == NULL)
        {
            fprintf(stderr, "%s: %s\n", argv[0], strerror(errno));
            exit(1);
        }

        while ((ent = readdir(dir))!= NULL)
        {
            char *name = ent->d_name;

            if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
                continue;

            if (verbose)
                printf(" %s\n", name);
        }

        if (verbose)
            printf("\n");

        if (closedir(dir)!= 0)
            fprintf(stderr, "%s: %s\n", argv[0], strerror(errno));
    }
    else
    {
        print_usage(argv[0]);
    }

    return 0;
}