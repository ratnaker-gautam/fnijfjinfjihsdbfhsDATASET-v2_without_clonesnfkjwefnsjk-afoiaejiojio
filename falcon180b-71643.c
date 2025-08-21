//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

typedef struct {
    char* input_file_path;
    char* output_file_path;
    char* encryption_key;
} EncryptorConfig;

void* encryptor_thread(void* config_ptr) {
    EncryptorConfig* config = (EncryptorConfig*) config_ptr;
    FILE* input_file = fopen(config->input_file_path, "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    FILE* output_file = fopen(config->output_file_path, "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }
    char encryption_key[MAX_LENGTH];
    strcpy(encryption_key, config->encryption_key);
    char buffer[MAX_LENGTH];
    int buffer_length = 0;
    while (fgets(buffer, MAX_LENGTH, input_file)!= NULL) {
        int buffer_length_before_encryption = strlen(buffer);
        for (int i = 0; i < buffer_length_before_encryption; i++) {
            buffer[i] = buffer[i] ^ encryption_key[i % strlen(encryption_key)];
        }
        fprintf(output_file, "%s", buffer);
        buffer_length += buffer_length_before_encryption + 1;
    }
    fclose(input_file);
    fclose(output_file);
}

int main(int argc, char** argv) {
    if (argc!= 5) {
        printf("Usage: %s input_file_path output_file_path encryption_key\n", argv[0]);
        exit(1);
    }
    EncryptorConfig config;
    config.input_file_path = argv[1];
    config.output_file_path = argv[2];
    config.encryption_key = argv[3];
    pthread_t thread_id;
    int thread_return_value;
    pthread_create(&thread_id, NULL, encryptor_thread, &config);
    pthread_join(thread_id, &thread_return_value);
    return 0;
}