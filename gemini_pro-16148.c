//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <linux/types.h>
#include <linux/perf_event.h>
#include <linux/hw_breakpoint.h>
#include <errno.h>

#define MAX_CPUS 1024
#define BUF_SIZE 1024

const char *perf_events[] = {
	"cycles",
	"instructions",
	"cache-misses",
	"branch-misses",
	"bus-cycles"
};

static unsigned long long get_total_cpu_usage(int cpu)
{
	char buf[BUF_SIZE];
	int fd;
	unsigned long long total = 0;

	snprintf(buf, BUF_SIZE, "/sys/devices/system/cpu/cpu%d/cpufreq/stats/total_time", cpu);

	fd = open(buf, O_RDONLY);
	if (fd < 0) {
		perror("open");
		return 0;
	}

	if (read(fd, buf, BUF_SIZE) < 0) {
		perror("read");
		close(fd);
		return 0;
	}

	close(fd);

	total = atoll(buf);

	return total;
}

static unsigned long long get_cpu_usage(int cpu, int event)
{
	char buf[BUF_SIZE];
	int fd;
	unsigned long long usage = 0;

	snprintf(buf, BUF_SIZE, "/sys/devices/system/cpu/cpu%d/events/%s/total_count", cpu, perf_events[event]);

	fd = open(buf, O_RDONLY);
	if (fd < 0) {
		perror("open");
		return 0;
	}

	if (read(fd, buf, BUF_SIZE) < 0) {
		perror("read");
		close(fd);
		return 0;
	}

	close(fd);

	usage = atoll(buf);

	return usage;
}

int main(void)
{
	int i, j;
	unsigned long long total_cpu_usage, cpu_usage;

	while (1) {
		for (i = 0; i < MAX_CPUS; i++) {
			total_cpu_usage = get_total_cpu_usage(i);
			if (total_cpu_usage == 0)
				continue;

			printf("CPU %2d: ", i);
			for (j = 0; j < sizeof(perf_events) / sizeof(perf_events[0]); j++) {
				cpu_usage = get_cpu_usage(i, j);
				printf("%s: %llu, ", perf_events[j], cpu_usage);
			}
			printf("\n");
		}

		sleep(1);
	}

	return 0;
}