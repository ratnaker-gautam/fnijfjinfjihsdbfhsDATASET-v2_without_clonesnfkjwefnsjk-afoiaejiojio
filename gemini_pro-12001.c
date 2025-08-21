//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: interoperable
#include <assert.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint32_t index_t;

bool next_permutation(index_t *p, size_t len)
{
	index_t i = len - 1, j, k;
	while (i > 0 && p[i - 1] >= p[i])
		i--;
	if (i == 0)
		return false;
	j = len - 1;
	while (p[j] <= p[i - 1])
		j--;
	k = p[i - 1];
	p[i - 1] = p[j];
	p[j] = k;
	j = len - 1;
	while (i < j) {
		k = p[i];
		p[i] = p[j];
		p[j] = k;
		i++;
		j--;
	}
	return true;
}

void init_permutation(index_t *p, size_t len)
{
	for (index_t i = 0; i < len; i++)
		p[i] = i;
}

void print_permutation(index_t *p, size_t len)
{
	for (index_t i = 0; i < len; i++)
		printf("%u ", p[i]);
	printf("\n");
}

int main(void)
{
	#define PERM_LEN 5
	index_t p[PERM_LEN];
	init_permutation(p, PERM_LEN);
	size_t count = 0;
	do {
		count++;
		print_permutation(p, PERM_LEN);
	} while (next_permutation(p, PERM_LEN));
	printf("Found %zu permutations\n", count);
	return EXIT_SUCCESS;
}