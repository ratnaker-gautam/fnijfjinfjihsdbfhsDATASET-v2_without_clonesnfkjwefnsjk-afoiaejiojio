//Falcon2-11B DATASET v1.0 Category: Digital Watermarking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void add_watermark(char* file_name, char* watermark) {
  FILE* fp = fopen(file_name, "rb");
  if (fp == NULL) {
    printf("Error opening file: %s\n", file_name);
    return;
  }

  FILE* fw = fopen(file_name, "wb");
  if (fw == NULL) {
    printf("Error opening file: %s\n", file_name);
    fclose(fp);
    return;
  }

  char buffer[4096];
  fread(buffer, 1, sizeof(buffer), fp);

  char* watermark_ptr = (char*) watermark;
  int watermark_size = strlen(watermark_ptr);
  int offset = 0;

  while (1) {
    int watermark_pos = (int) (offset * watermark_size);
    int watermark_count = watermark_size / 2;

    if (watermark_count < 1) {
      fwrite(buffer, 1, sizeof(buffer), fw);
      break;
    }

    for (int i = 0; i < watermark_count; i++) {
      int rand_offset = rand() % watermark_size;
      buffer[watermark_pos + rand_offset] = buffer[watermark_pos + rand_offset + watermark_size];
      buffer[watermark_pos + rand_offset + watermark_size] = buffer[watermark_pos + rand_offset];
    }

    fwrite(buffer, 1, sizeof(buffer), fw);

    offset++;
    if (offset >= 1000000) {
      offset = 0;
    }
  }

  fclose(fp);
  fclose(fw);
}

int main() {
  char* file_name = "input.jpg";
  char* watermark = "watermark";
  add_watermark(file_name, watermark);

  return 0;
}