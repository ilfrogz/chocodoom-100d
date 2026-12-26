#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "dryos.h"
#include "m_misc.h"
#include "w_file.h"
#include "z_zone.h"
#include "i_system.h"

typedef struct
{
    wad_file_t wad;
    FILE* fstream;
} stdc_wad_file_t;

extern wad_file_class_t stdc_wad_file;

static wad_file_t *W_StdC_OpenFile(char *path)
{
    stdc_wad_file_t *result;
    FILE* file = FIO_OpenFile(path, O_RDONLY);
    if (file == NULL || file == (void*)-1)
    {
        uart_printf("W_StdC_OpenFile FAILED: %s (fd=0x%x)\n", path, (int)file);
        return NULL;
    }
    uart_printf("W_StdC_OpenFile OK: %s (fd=0x%x)\n", path, (int)file);
    result = Z_Malloc(sizeof(stdc_wad_file_t), PU_STATIC, 0);
    result->wad.file_class = &stdc_wad_file;
    result->wad.mapped = NULL;
    result->wad.length = M_FileLength(file);
    result->fstream = file;
    return &result->wad;
}

static void W_StdC_CloseFile(wad_file_t *wad)
{
    stdc_wad_file_t *stdc_wad = (stdc_wad_file_t *) wad;
    FIO_CloseFile(stdc_wad->fstream);
    Z_Free(stdc_wad);
}

size_t W_StdC_Read(wad_file_t *wad, unsigned int offset,
                   void *buffer, size_t buffer_len)
{
    stdc_wad_file_t *stdc_wad = (stdc_wad_file_t *) wad;
    FIO_SeekSkipFile(stdc_wad->fstream, offset, SEEK_SET);
    return FIO_ReadFile(stdc_wad->fstream, buffer, buffer_len);
}

wad_file_class_t stdc_wad_file =
{
    W_StdC_OpenFile,
    W_StdC_CloseFile,
    W_StdC_Read,
};
