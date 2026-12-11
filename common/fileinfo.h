#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <assert.h>
#include <errno.h>

enum err_open_t 
{
    OPEN_OK = 0,
    OPEN_ERROR_FILE_NAME,
    OPEN_ERROR_FILE_OPEN,
    OPEN_ERROR_FILE_CLOSE,
    OPEN_ERROR_ARGC_COUNT,
    OPEN_ERROR_FILE_GET_DESCRIPTOR,
    OPEN_ERROR_FILE_GET_SIZE,
    OPEN_ERROR_FILE_COPY_TO_BUFFER,
    OPEN_ERROR_FILE_READ,
};

struct file_info 
{
    char*       buffer;
    size_t      size_array;
    FILE*       file;
};

const char* OpenErrToStr   (err_open_t err);

err_open_t GetFileInfo     (int argc, const char** argv, file_info* file_struct);
err_open_t PutInFileInfo   (file_info* file_struct);
err_open_t GetFileSize     (file_info* file_struct);
err_open_t CopyFileToBuff  (file_info* file_struct);

void       DestroyFileInfo (file_info* file_struct);
