//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: statistical
void compress(char *input, char *output) {
    int i, j;
    char *ptr;
    int len = strlen(input);
    int freq[256];
    int count[256];
    int cnt = 0;
    memset(freq, 0, sizeof(freq));
    memset(count, 0, sizeof(count));
    for (i = 0; i < len; i++) {
        freq[input[i]]++;
    }
    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            count[i] = cnt++;
        }
    }
    ptr = output;
    for (i = 0; i < len; i++) {
        *ptr++ = count[input[i]];
    }
    *ptr++ = '\0';
}

void decompress(char *input, char *output) {
    int i, j;
    char *ptr;
    int len = strlen(input);
    int freq[256];
    int count[256];
    memset(freq, 0, sizeof(freq));
    memset(count, 0, sizeof(count));
    for (i = 0; i < len; i++) {
        freq[input[i]]++;
    }
    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            count[i] = (char)i;
        }
    }
    ptr = output;
    for (i = 0; i < len; i++) {
        *ptr++ = count[input[i]];
    }
    *ptr++ = '\0';
}

int main() {
    char input[] = "Hello, World!";
    char output[100];
    compress(input, output);
    printf("Compressed: %s\n", output);
    decompress(output, input);
    printf("Decompressed: %s\n", input);
    return 0;
}