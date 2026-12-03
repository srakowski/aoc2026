#ifndef _FILELIB_H_
#define _FILELIB_H_

typedef struct fileAllLines FILE_ALL_LINES;

FILE_ALL_LINES* flib_ReadAllLines(const char* path);
void flib_Destroy(FILE_ALL_LINES* self);
int flib_GetCount(const FILE_ALL_LINES* self);
const char* flib_GetLine(const FILE_ALL_LINES* self, int index);

#endif // !_FILELIB_H_
