//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// File system simulation data structures
typedef struct
{
  char name[32];
  int size;
  int block_count;
  int blocks[16];
} file_t;

typedef struct
{
  file_t files[16];
  int block_size;
  int block_count;
  char blocks[1024];
} disk_t;

// File system simulation functions
void format_disk(disk_t *disk, int block_size, int block_count)
{
  memset(disk, 0, sizeof(disk_t));
  disk->block_size = block_size;
  disk->block_count = block_count;
}

int create_file(disk_t *disk, const char *name, int size)
{
  for (int i = 0; i < 16; i++)
  {
    if (disk->files[i].name[0] == '\0')
    {
      strcpy(disk->files[i].name, name);
      disk->files[i].size = size;
      disk->files[i].block_count = (size + disk->block_size - 1) / disk->block_size;
      for (int j = 0; j < disk->files[i].block_count; j++)
      {
        disk->files[i].blocks[j] = -1;
      }
      return 0;
    }
  }
  return -1;
}

int write_file(disk_t *disk, const char *name, const void *data, int size)
{
  for (int i = 0; i < 16; i++)
  {
    if (strcmp(disk->files[i].name, name) == 0)
    {
      int block_offset = 0;
      while (size > 0)
      {
        int block_index = -1;
        for (int j = 0; j < disk->files[i].block_count; j++)
        {
          if (disk->files[i].blocks[j] == -1)
          {
            block_index = j;
            break;
          }
        }
        if (block_index == -1)
        {
          return -1;
        }
        int block_size = disk->block_size;
        if (size < block_size)
        {
          block_size = size;
        }
        memcpy(&disk->blocks[disk->files[i].blocks[block_index] * disk->block_size], data + block_offset, block_size);
        size -= block_size;
        block_offset += block_size;
        disk->files[i].blocks[block_index] = block_index;
      }
      return 0;
    }
  }
  return -1;
}

int read_file(disk_t *disk, const char *name, void *data, int size)
{
  for (int i = 0; i < 16; i++)
  {
    if (strcmp(disk->files[i].name, name) == 0)
    {
      int block_offset = 0;
      while (size > 0)
      {
        if (disk->files[i].blocks[block_offset] == -1)
        {
          return -1;
        }
        int block_size = disk->block_size;
        if (size < block_size)
        {
          block_size = size;
        }
        memcpy(data + block_offset, &disk->blocks[disk->files[i].blocks[block_offset] * disk->block_size], block_size);
        size -= block_size;
        block_offset += block_size;
      }
      return 0;
    }
  }
  return -1;
}

int main()
{
  // Create a virtual disk
  disk_t disk;
  format_disk(&disk, 512, 2048);

  // Create a new file
  if (create_file(&disk, "FILE1", 1024) == 0)
  {
    printf("File created successfully\n");
  }
  else
  {
    printf("Error creating file\n");
  }

  // Write data to the file
  const char *data = "Hello, world!";
  if (write_file(&disk, "FILE1", data, strlen(data)) == 0)
  {
    printf("Data written to file successfully\n");
  }
  else
  {
    printf("Error writing data to file\n");
  }

  // Read data from the file
  char buffer[1024];
  if (read_file(&disk, "FILE1", buffer, 1024) == 0)
  {
    printf("Data read from file successfully: %s\n", buffer);
  }
  else
  {
    printf("Error reading data from file\n");
  }

  return 0;
}