//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

#define MAX_WORDS 1000

static int cmpfunc (const void * a, const void * b) {
   return strcmp(*(const char **) a, *(const char **) b);
}

int main(int argc, char *argv[])
{
	FILE *fp;
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	char *words[MAX_WORDS];
	int word_count = 0;
	int i, j;
	int frequencies[MAX_WORDS];

	if (argc < 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		return EXIT_FAILURE;
	}

	fp = fopen(argv[1], "r");
	if (fp == NULL) {
		perror("fopen");
		return EXIT_FAILURE;
	}

	while ((read = getline(&line, &len, fp)) != -1) {
		char *word = strtok(line, " ,.-");
		while (word != NULL) {
			if (word_count == MAX_WORDS) {
				fprintf(stderr, "Too many words in file\n");
				return EXIT_FAILURE;
			}
			words[word_count] = strdup(word);
			if (words[word_count] == NULL) {
				perror("strdup");
				return EXIT_FAILURE;
			}
			word_count++;
			word = strtok(NULL, " ,.-");
		}
	}

	fclose(fp);

	qsort(words, word_count, sizeof(char *), cmpfunc);

	for (i = 0; i < word_count; i++) {
		frequencies[i] = 1;
		for (j = i + 1; j < word_count; j++) {
			if (strcmp(words[i], words[j]) == 0) {
				frequencies[i]++;
				frequencies[j] = 0;
			}
		}
	}

	for (i = 0; i < word_count; i++) {
		if (frequencies[i] != 0) {
			printf("%s: %d\n", words[i], frequencies[i]);
		}
		free(words[i]);
	}

	free(line);

	return EXIT_SUCCESS;
}