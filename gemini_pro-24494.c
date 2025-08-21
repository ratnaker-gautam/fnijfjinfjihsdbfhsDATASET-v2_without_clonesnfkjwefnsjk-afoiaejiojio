//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE (MAX_INPUT_SIZE * 2)

typedef struct {
	char *input;
	size_t input_size;
	char *output;
	size_t output_size;
} compression_context;

int compress(compression_context *ctx)
{
	size_t i, j;
	char *p, *q;

	p = ctx->input;
	q = ctx->output;

	for (i = 0, j = 0; i < ctx->input_size; i++) {
		if (p[i] == p[j]) {
			q[j] = p[i];
			j++;
		} else {
			q[j] = p[i];
			j++;
		}
	}

	ctx->output_size = j;

	return 0;
}

int main(void)
{
	compression_context ctx;
	char input[MAX_INPUT_SIZE];
	char output[MAX_OUTPUT_SIZE];

	ctx.input = input;
	ctx.input_size = 0;
	ctx.output = output;
	ctx.output_size = 0;

	printf("Enter text to compress: ");
	fgets(input, MAX_INPUT_SIZE, stdin);

	ctx.input_size = strlen(input);

	if (compress(&ctx) < 0) {
		printf("Error compressing text.\n");
		return EXIT_FAILURE;
	}

	printf("Compressed text: %s\n", output);

	return EXIT_SUCCESS;
}