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
    IS_OK = 0,
    ERROR_FILE_NAME,
    ERROR_FILE_OPEN,
    ERROR_FILE_CLOSE,
    ERROR_ARGC_COUNT,
    ERROR_FILE_GET_DESCRIPTOR,
    ERROR_FILE_GET_SIZE,
    ERROR_FILE_COPY_TO_BUFFER,
    ERROR_FILE_READ,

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
