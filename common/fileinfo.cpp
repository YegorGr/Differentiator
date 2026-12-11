#include "fileinfo.h"

const char* OpenErrToStr (err_open_t err)
{
    switch (err)
    {
        case IS_OK:                      return "ok";
        case ERROR_FILE_NAME:            return "incorrect file name";
        case ERROR_FILE_OPEN:            return "cannot open file";
        case ERROR_FILE_CLOSE:           return "cannot close file";
        case ERROR_ARGC_COUNT:           return "file name is not given";
        case ERROR_FILE_GET_DESCRIPTOR:  return "cannot get file descriptor";
        case ERROR_FILE_GET_SIZE:        return "cannot get file size (or file is empty)";
        case ERROR_FILE_COPY_TO_BUFFER:  return "no memory for file buffer";
        case ERROR_FILE_READ:            return "cannot read file";
        default:                         return "unknown error";
    }
}

err_open_t GetFileInfo (int argc, const char** argv, file_info* file_struct)
{
    assert(file_struct);
    assert(argv);

    if (argc < 2)
        return ERROR_ARGC_COUNT;

    file_struct->file = fopen(argv[1], "r");
    if (file_struct->file == nullptr)
        return ERROR_FILE_OPEN;

    err_open_t err = PutInFileInfo(file_struct);

    int close_result  = fclose(file_struct->file);
    file_struct->file = nullptr;

    if (err != IS_OK)
    {
        DestroyFileInfo(file_struct);
        return err;
    }

    if (close_result != 0)
    {
        DestroyFileInfo(file_struct);
        return ERROR_FILE_CLOSE;
    }

    return IS_OK;
}

err_open_t PutInFileInfo (file_info* file_struct)
{
    assert(file_struct);

    err_open_t err = IS_OK;

    if ((err = GetFileSize   (file_struct)) != IS_OK) return err;
    if ((err = CopyFileToBuff(file_struct)) != IS_OK) return err;

    return err;
}

void DestroyFileInfo (file_info* file_struct)
{
    assert(file_struct);

    free(file_struct->buffer);

    if (file_struct->file != nullptr)
        fclose(file_struct->file);

    file_struct->buffer     = nullptr;
    file_struct->file       = nullptr;
    file_struct->size_array = 0;
}

err_open_t GetFileSize (file_info* file_struct)
{
    assert(file_struct);
    assert(file_struct->file);

    struct stat mystat = {};
    int descriptor     = fileno(file_struct->file);

    if (descriptor == -1) return ERROR_FILE_GET_DESCRIPTOR;

    if (fstat(descriptor, &mystat) == -1) return ERROR_FILE_GET_SIZE;

    size_t size_array = mystat.st_size + 1;

    if (size_array <= 1) return ERROR_FILE_GET_SIZE;

    file_struct->size_array = size_array;

    return IS_OK;
}

err_open_t CopyFileToBuff (file_info* file_struct)
{
    assert(file_struct);
    assert(file_struct->file);

    char* buffer = (char*) calloc(file_struct->size_array, sizeof(char));
    if (buffer == nullptr) return ERROR_FILE_COPY_TO_BUFFER;

    fread(buffer, sizeof(char), file_struct->size_array - 1, file_struct->file);

    file_struct->buffer = buffer;

    return IS_OK;
}