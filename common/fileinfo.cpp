#include "fileinfo.h"

static err_open_t CopyFileToBuff  (file_info* file_struct);
static err_open_t PutInFileInfo   (file_info* file_struct);
static void       DestroyFileInfo (file_info* file_struct);
static err_open_t GetFileSize     (file_info* file_struct);
static err_open_t CopyFileToBuff  (file_info* file_struct);

const char* OpenErrToStr (err_open_t err)
{
    switch (err)
    {
        case OPEN_OK:                         return "ok";
        case OPEN_ERROR_ARGC_COUNT:           return "incorrect file name";
        case OPEN_ERROR_FILE_OPEN:            return "cannot open file";
        case OPEN_ERROR_FILE_CLOSE:           return "cannot close file";
        case OPEN_ERROR_FILE_NAME:            return "file name is not given";
        case OPEN_ERROR_FILE_GET_DESCRIPTOR:  return "cannot get file descriptor";
        case OPEN_ERROR_FILE_GET_SIZE:        return "cannot get file size (or file is empty)";
        case OPEN_ERROR_FILE_COPY_TO_BUFFER:  return "no memory for file buffer";
        case OPEN_ERROR_FILE_READ:            return "cannot read file";
        default:                              assert(0);
    }
}

err_open_t GetFileInfo (int argc, const char** argv, file_info* file_struct)
{
    assert(file_struct); //TODO new function
    assert(argv);     //NOTE - getopt read (parser)

    if (argc < 2)
        return OPEN_ERROR_ARGC_COUNT;

    file_struct->file = fopen(argv[1], "r");
    if (file_struct->file == nullptr)
        return OPEN_ERROR_FILE_OPEN;

    err_open_t err = PutInFileInfo(file_struct); 

    int close_result  = fclose(file_struct->file);
    file_struct->file = nullptr;

    if (err != OPEN_OK)
    {
        DestroyFileInfo(file_struct);
        return err;
    }

    if (close_result != 0)
    {
        DestroyFileInfo(file_struct);
        return OPEN_ERROR_FILE_CLOSE;
    }

    return OPEN_OK;
}

static err_open_t PutInFileInfo (file_info* file_struct)
{
    assert(file_struct);

    err_open_t err = OPEN_OK;

    if ((err = GetFileSize   (file_struct)) != OPEN_OK) return err;
    if ((err = CopyFileToBuff(file_struct)) != OPEN_OK) return err;

    return err;
}

static void DestroyFileInfo (file_info* file_struct)
{
    assert(file_struct); //NOTE if Destroy dont assert do if

    free(file_struct->buffer);

    if (file_struct->file != nullptr)
        fclose(file_struct->file);

    file_struct->buffer     = nullptr;
    file_struct->file       = nullptr;
    file_struct->size_array = 0;
}

static err_open_t GetFileSize (file_info* file_struct)
{
    assert(file_struct);
    assert(file_struct->file);

    struct stat mystat = {};
    int descriptor     = fileno(file_struct->file);

    if (descriptor == -1) return OPEN_ERROR_FILE_GET_DESCRIPTOR;

    if (fstat(descriptor, &mystat) == -1) return OPEN_ERROR_FILE_GET_SIZE;

    size_t size_array = mystat.st_size + 1; //TODO new func 

    if (size_array <= 1) return OPEN_ERROR_FILE_GET_SIZE;

    file_struct->size_array = size_array;

    return OPEN_OK;
}

static err_open_t CopyFileToBuff (file_info* file_struct)
{
    assert(file_struct);
    assert(file_struct->file);

    char* buffer = (char*) calloc(file_struct->size_array, sizeof(char));
    if (buffer == nullptr) return OPEN_ERROR_FILE_COPY_TO_BUFFER;

    fread(buffer, sizeof(char), file_struct->size_array - 1, file_struct->file);

    file_struct->buffer = buffer;

    return OPEN_OK;
}