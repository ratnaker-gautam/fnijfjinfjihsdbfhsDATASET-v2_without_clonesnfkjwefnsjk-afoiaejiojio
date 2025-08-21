//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: Cryptic
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

typedef struct {
	char *cmd;
	size_t cmdlen;
	int delay;
	int priority;
} task_t;

int main(int argc, char *argv[]) {
	int ntasks = 0;
	task_t *tasks = NULL;
	int fd = open("tasks.txt", O_RDONLY);
	if (fd < 0) {
		perror("open");
		return -1;
	}

	char *buf = malloc(1024);
	if (!buf) {
		perror("malloc");
		return -1;
	}

	while (1) {
		ssize_t nread = read(fd, buf, 1024);
		if (nread <= 0) {
			break;
		}
		ntasks++;
		tasks = realloc(tasks, sizeof(task_t) * ntasks);
		if (!tasks) {
			perror("realloc");
			return -1;
		}
		tasks[ntasks - 1].cmd = malloc(nread);
		if (!tasks[ntasks - 1].cmd) {
			perror("malloc");
			return -1;
		}
		tasks[ntasks - 1].cmdlen = nread;
		tasks[ntasks - 1].delay = 0;
		tasks[ntasks - 1].priority = 0;
		memcpy(tasks[ntasks - 1].cmd, buf, nread);
		buf[nread - 1] = '\0';
		printf("%s", buf);
	}

	close(fd);
	free(buf);

	int i;
	for (i = 0; i < ntasks; i++) {
		pid_t pid = fork();
		if (pid == 0) {
			sleep(tasks[i].delay);
			execlp(tasks[i].cmd, tasks[i].cmd, NULL);
			perror("execlp");
			_exit(1);
		} else if (pid < 0) {
			perror("fork");
			return -1;
		}
	}

	while (wait(NULL) > 0);

	return 0;
}