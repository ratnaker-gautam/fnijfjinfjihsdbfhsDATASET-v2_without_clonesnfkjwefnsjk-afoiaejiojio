//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/resource.h>

void print_usage(char *name)
{
	printf("Usage: %s [-h] [-s] [-u]\n", name);
	printf("Options:\n");
	printf("  -h  Print this help message and exit.\n");
	printf("  -s  Show system information.\n");
	printf("  -u  Show user information.\n");
}

int main(int argc, char **argv)
{
	int opt;
	int show_system = 0;
	int show_user = 0;

	while ((opt = getopt(argc, argv, "hsu")) != -1)
	{
		switch (opt)
		{
		case 'h':
			print_usage(argv[0]);
			exit(EXIT_SUCCESS);
		case 's':
			show_system = 1;
			break;
		case 'u':
			show_user = 1;
			break;
		default:
			fprintf(stderr, "Invalid option: %c\n", opt);
			print_usage(argv[0]);
			exit(EXIT_FAILURE);
		}
	}

	if (!show_system && !show_user)
	{
		fprintf(stderr, "No options specified. Please specify either -s or -u.\n");
		print_usage(argv[0]);
		exit(EXIT_FAILURE);
	}

	if (show_system)
	{
		struct utsname buf;
		if (uname(&buf) == -1)
		{
			perror("uname");
			exit(EXIT_FAILURE);
		}

		printf("System information:\n");
		printf("  Sysname: %s\n", buf.sysname);
		printf("  Nodename: %s\n", buf.nodename);
		printf("  Release: %s\n", buf.release);
		printf("  Version: %s\n", buf.version);
		printf("  Machine: %s\n", buf.machine);
	}

	if (show_user)
	{
		struct rlimit rlim;
		if (getrlimit(RLIMIT_CPU, &rlim) == -1)
		{
			perror("getrlimit");
			exit(EXIT_FAILURE);
		}

		printf("User information:\n");
		printf("  CPU time limit: %ld\n", rlim.rlim_cur);
		printf("  CPU time usage: %ld\n", rlim.rlim_max);
	}

	return EXIT_SUCCESS;
}