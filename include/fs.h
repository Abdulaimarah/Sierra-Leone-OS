#ifndef FS_H
#define FS_H

#include "types.h"

#define MAX_FILES 16
#define MAX_FILE_SIZE 512

typedef struct {
    char name[32];
    char data[MAX_FILE_SIZE];
    int size;
    uint8_t is_used;
} File;

void fs_init(void);
int fs_create(const char* name);
int fs_write(const char* name, const char* text);
void fs_ls(void);
void fs_cat(const char* name);

#endif
