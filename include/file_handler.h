#ifndef FILE_HANDLER
#define FILE_HANDLER

#include "data.h"

int LoadData(Data *data, const char *filename);

int WriteData(const Data *data, const char *filename);

#endif