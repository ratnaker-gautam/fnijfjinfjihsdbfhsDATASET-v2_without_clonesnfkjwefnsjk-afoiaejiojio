//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <signal.h>

static char question[] = "How many times is 'Hello World' printed onto the screen?";
int iterations, count;

static void usage(const char *progname)
{
	printf("Usage: %s [-i <iterations>]", progname);
	printf(" where <iterations> is a positive integer representing the number of times to execute the loop.\n");
}

static int calculate(int fd)
{
	struct rusage rusage;
	int looptime;

	lseek(fd, 0, SEEK_SET);

	getrusage(RUSAGE_SELF, &rusage);
	looptime = rusage.ru_utime.tv_sec * 1000 + rusage.ru_utime.tv_usec / 1000;

	return (iterations * 1000) / looptime;
}

static int checkAnswer()
{
	char answer[8];

	while (1) {
		printf("Your answer: ");
		if (scanf("%s", answer) != 1) {
			printf("Invalid answer. Please try again.\n");
			continue;
		}
		if (atoi(answer) != count) {
			printf("Incorrect answer. Please try again.\n");
			continue;
		}
		break;
	}

	return 0;
}

static void executeLoop(int fd)
{
	struct rusage rusage;
	int i;

	getrusage(RUSAGE_SELF, &rusage);
	for (i = 0; i < iterations; i++) {
		lseek(fd, 0, SEEK_SET);
		printf("Hello World\n");
	}
	getrusage(RUSAGE_SELF, &rusage);
	count = calculate(fd);
	
	printf("CPU usage: %d%%\n", count);
	printf("The program printed 'Hello World' %d times.\n", count);
}

int main(int argc, char *argv[])
{
	int c, fd;
	struct rlimit rlim;

	if (argc < 2) {
		usage(argv[0]);
		return -1;
	}

	while ((c = getopt(argc, argv, "i:")) != -1) {
		switch (c) {
		case 'i':
			iterations = atoi(optarg);
			if (iterations <= 0) {
				printf("Invalid number of iterations. Please provide a positive integer.\n");
				return -1;
			}
			break;
		default:
			usage(argv[0]);
			return -1;
		}
	}

	if (getrlimit(RLIMIT_CPU, &rlim) == -1) {
		perror("getrlimit");
		return -1;
	}
	if (rlim.rlim_max == RLIM_INFINITY) {
		printf("CPU time limit is not set. Please set a CPU time limit to proceed.\n");
		return -1;
	}

	if ((fd = open("/dev/cpuacct/tasks/self/usage", O_RDONLY)) == -1) {
		if (errno == ENOENT) {
			printf("The kernel does not support CPU accounting. Please enable CPU accounting to proceed.\n");
			return -1;
		}
		perror("open");
		return -1;
	}

	executeLoop(fd);

	checkAnswer();

	close(fd);

	return 0;
}