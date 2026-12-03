#include <assert.h>
#include "std.h"
#include "filelib.h"

struct fileAllLines
{
	int count;
	char** lines;
};

FILE_ALL_LINES* flib_ReadAllLines(const char* path)
{
	FILE* file = fopen(path, "r");
	if (file == NULL)
	{
		printf("Failed to read file at \"%s\".\n", path);
		return NULL;
	}

	FILE_ALL_LINES* self = calloc(1, sizeof(*self));
	if (self == NULL)
	{
		printf("Memory allocation failed.\n");
		fclose(file);
		return NULL;
	}

	char* line = NULL;
	size_t length = 0;
	size_t capacity = 0;
	int success = 0;

	for (;;)
	{
		int ch = fgetc(file);

		if (ferror(file))
			break;

		if (ch == EOF && length == 0)
		{
			success = 1;
			break;
		}

		if (length + 1 >= capacity)
		{
			size_t new_capacity = capacity ? capacity * 2 : 128;
			char* buffer = realloc(line, new_capacity);

			if (buffer == NULL)
				break;

			line = buffer;
			capacity = new_capacity;
		}

		if (ch == '\n' || ch == EOF)
		{
			line[length] = '\0';

			char** lines = realloc(
				self->lines,
				(self->count + 1) * sizeof(char*)
			);

			if (lines == NULL)
				break;

			self->lines = lines;
			self->lines[self->count++] = line;

			line = NULL;
			length = 0;
			capacity = 0;
		}
		else
		{
			line[length++] = (char)ch;
		}
	}

	free(line);
	fclose(file);

	if (!success)
	{
		flib_Destroy(self);
		return NULL;
	}

	return self;
}

void flib_Destroy(FILE_ALL_LINES* self)
{
	assert(self);

	for (int i = 0; i < self->count; i++)
		free(self->lines[i]);

	free(self->lines);
	free(self);
}

int flib_GetCount(const FILE_ALL_LINES* self)
{
	assert(self);
	return self == NULL ? 0 : self->count;
}

const char* flib_GetLine(const FILE_ALL_LINES* self, int index)
{
	assert(self);

	if (self == NULL || index < 0 || index >= self->count)
		return NULL;

	return self->lines[index];
}