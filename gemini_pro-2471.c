//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <limits.h>

#define MAX_PATH ULONG_MAX

struct options {
    char *path;
    char *output;
    int verbose;
};

static void usage(const char *progname)
{
    fprintf(stderr, "Usage: %s [options] <path>\n", progname);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  -o <output>  Output file (default: stdout)\n");
    fprintf(stderr, "  -v           Verbose output\n");
    fprintf(stderr, "  -h           Display this help message\n");
}

static int parse_args(int argc, char **argv, struct options *opts)
{
    int c;

    while ((c = getopt(argc, argv, "o:vh")) != -1) {
        switch (c) {
        case 'o':
            opts->output = optarg;
            break;
        case 'v':
            opts->verbose = 1;
            break;
        case 'h':
            usage(argv[0]);
            exit(0);
        default:
            usage(argv[0]);
            exit(1);
        }
    }

    if (optind != argc - 1) {
        usage(argv[0]);
        exit(1);
    }

    opts->path = argv[optind];
    return 0;
}

static int extract_metadata(const char *path, FILE *output)
{
    struct stat st;
    int fd;
    char buff[8192];
    size_t sz;

    if (lstat(path, &st) == 0) {
        if (S_ISREG(st.st_mode)) {
            fd = open(path, O_RDONLY);
            if (fd >= 0) {
                while ((sz = read(fd, buff, sizeof(buff))) > 0) {
                    fwrite(buff, sz, 1, output);
                }
                close(fd);
            }
        }
    }

    return 0;
}

int main(int argc, char **argv)
{
    struct options opts;
    FILE *output;

    memset(&opts, 0, sizeof(opts));
    if (parse_args(argc, argv, &opts)) {
        return 1;
    }

    output = stdout;
    if (opts.output) {
        output = fopen(opts.output, "wb");
        if (!output) {
            fprintf(stderr, "Error opening output file: %s\n", strerror(errno));
            return 1;
        }
    }

    extract_metadata(opts.path, output);

    if (opts.output) {
        fclose(output);
    }

    return 0;
}