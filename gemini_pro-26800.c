//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>

#define LEN 100
#define WAIT 3
#define WORDS "the quick brown fox jumped over the lazy dog"

static char buf[LEN + 1];
static char *word;
static int pos;
static int len;
static int start;
static int stop;
static int errors;
static int wpm;

static void quit(int sig)
{
	printf("\nQuitting...\n");
	exit(0);
}

static void init()
{
	struct sigaction sa;

	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = quit;
	sigaction(SIGINT, &sa, NULL);

	word = strdup(WORDS);
	len = strlen(word);
	start = time(NULL);
}

static void cleanup()
{
	free(word);
}

static void update()
{
	time_t now = time(NULL);

	if (now - stop > WAIT) {
		errors = len - pos;
		wpm = 6 * len / (now - start);
		stop = now;
		printf("Errors: %d, WPM: %d\n", errors, wpm);
		memset(buf, 0, sizeof(buf));
		pos = 0;
	}
}

static void input(char c)
{
	if (c == '\n') {
		if (strcmp(buf, word) == 0) {
			pos = len;
		} else {
			errors++;
		}
		update();
	} else if (c == '\177' || c == '\b') {
		if (pos > 0) {
			buf[pos - 1] = '\0';
			pos--;
		}
	} else if (c >= 'a' && c <= 'z') {
		buf[pos++] = c;
		buf[pos] = '\0';
	}
}

static void draw()
{
	int i;

	printf("%s", buf);
	for (i = pos; i < len; i++) {
		printf(" ");
	}
	printf("\n");
}

static void run()
{
	int c;

	while (1) {
		draw();
		c = getchar();
		input(c);
	}
}

int main(int argc, char *argv[])
{
	init();
	run();
	cleanup();
	return 0;
}