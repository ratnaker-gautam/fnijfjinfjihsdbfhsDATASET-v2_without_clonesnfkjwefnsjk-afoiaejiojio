//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <time.h>
#include <math.h>

#define STOCK_MAX_NAME_LEN 32
#define STOCK_MAX_SYMBOL_LEN 8
#define STOCK_MAX_COUNT 100

struct stock {
	char name[STOCK_MAX_NAME_LEN];
	char symbol[STOCK_MAX_SYMBOL_LEN];
	double price;
	double change;
	double percent_change;
};

struct stock_list {
	struct stock stocks[STOCK_MAX_COUNT];
	int count;
};

int compare_stocks(const void *a, const void *b) {
	const struct stock *sa = (const struct stock *)a;
	const struct stock *sb = (const struct stock *)b;
	return strcmp(sa->symbol, sb->symbol);
}

struct stock_list *read_stocks(const char *filename) {
	struct stock_list *list = malloc(sizeof(struct stock_list));
	if (!list) {
		perror("malloc");
		return NULL;
	}
	list->count = 0;

	int fd = open(filename, O_RDONLY);
	if (fd == -1) {
		perror("open");
		free(list);
		return NULL;
	}

	char buffer[1024];
	while (1) {
		ssize_t nread = read(fd, buffer, sizeof(buffer) - 1);
		if (nread == -1) {
			if (errno == EINTR) {
				continue;
			}
			perror("read");
			close(fd);
			free(list);
			return NULL;
		}
		if (nread == 0) {
			break;
		}
		buffer[nread] = '\0';
		char *ptr = buffer;
		while (*ptr) {
			char *line = ptr;
			ptr = strchr(line, '\n');
			if (ptr) {
				*ptr++ = '\0';
			}
			if (*line) {
				struct stock *stock = &list->stocks[list->count++];
				char *name = strtok(line, ",");
				char *symbol = strtok(NULL, ",");
				char *price = strtok(NULL, ",");
				char *change = strtok(NULL, ",");
				char *percent_change = strtok(NULL, ",");
				if (name && symbol && price && change && percent_change) {
					strncpy(stock->name, name, sizeof(stock->name) - 1);
					strncpy(stock->symbol, symbol, sizeof(stock->symbol) - 1);
					stock->price = atof(price);
					stock->change = atof(change);
					stock->percent_change = atof(percent_change);
				}
			}
		}
	}

	close(fd);
	qsort(list->stocks, list->count, sizeof(list->stocks[0]), compare_stocks);
	return list;
}

void free_stocks(struct stock_list *list) {
	free(list);
}

void print_stocks(struct stock_list *list) {
	printf("Symbol\tName\t\tPrice\tChange\t%% Change\n");
	for (int i = 0; i < list->count; i++) {
		struct stock *stock = &list->stocks[i];
		printf("%s\t%s\t%.2f\t%.2f\t%.2f%%\n", stock->symbol, stock->name, stock->price, stock->change, stock->percent_change);
	}
}

int main(int argc, char **argv) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		return EXIT_FAILURE;
	}

	struct stock_list *list = read_stocks(argv[1]);
	if (!list) {
		return EXIT_FAILURE;
	}

	print_stocks(list);
	free_stocks(list);

	return EXIT_SUCCESS;
}