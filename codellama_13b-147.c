//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: brave
void compress(char *input, char *output, int input_size, int output_size) {
    int i, j, k;
    int code_length = 8;
    char code[code_length];
    char last_char = 'a';
    int last_code = 0;

    for (i = 0, j = 0, k = 0; i < input_size; i++) {
        if (input[i] != last_char) {
            last_char = input[i];
            code[k] = last_char;
            last_code = k;
            k++;
        } else {
            code[k] = last_code;
        }
        if (k == code_length) {
            output[j] = code[0];
            j++;
            for (int m = 1; m < k; m++) {
                output[j] = code[m];
                j++;
            }
            k = 0;
        }
    }
    if (k > 0) {
        output[j] = code[0];
        j++;
        for (int m = 1; m < k; m++) {
            output[j] = code[m];
            j++;
        }
    }
}

void decompress(char *input, char *output, int input_size, int output_size) {
    int i, j, k;
    int code_length = 8;
    char code[code_length];
    char last_char = 'a';
    int last_code = 0;

    for (i = 0, j = 0, k = 0; i < input_size; i++) {
        code[k] = input[i];
        k++;
        if (k == code_length) {
            last_char = code[0];
            last_code = 0;
            k = 0;
            output[j] = last_char;
            j++;
        } else {
            if (code[k] != last_code) {
                last_char = code[k];
                last_code = code[k];
                output[j] = last_char;
                j++;
            }
        }
    }
}

int main() {
    char input[] = "abcdefghijklmnopqrstuvwxyz";
    char output[100];
    int input_size = 26;
    int output_size = 100;

    compress(input, output, input_size, output_size);
    decompress(output, input, input_size, output_size);

    return 0;
}