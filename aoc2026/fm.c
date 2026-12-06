#include <assert.h>
#include "std.h"
#include "fm.h"

FM_INSTRUCTION fm_Parse(const char* instruction)
{
	FM_INSTRUCTION ins = { FM_NOOP, 0 };

	char buffer[8];
	memset(buffer, 0, sizeof(buffer));
	char* end;

	// strip [ ]
	memcpy(buffer, instruction + 1, strlen(instruction) - 2);
	printf("\"%s\": ", buffer);

	if (strcmp(buffer, "oct") == 0)
	{
		ins.op = FM_OCTALIFY;
		printf("OCTALIFY\n");
	}
	else if (strcmp(buffer, "bksp") == 0)
	{
		ins.op = FM_BACKSPACE;
		printf("BACKSPACE\n");
	}
	else if (buffer[0] == '*')
	{
		ins.op = FM_MULTIPLY;
		ins.value = strtol(&buffer[1], &end, 10);
		printf("MULTIPLY %ld\n", ins.value);
	}
	else if (buffer[0] == '/')
	{
		ins.op = FM_DIVIDE;
		ins.value = strtol(&buffer[1], &end, 10);
		printf("DIVIDE %ld\n", ins.value);
	}
	else if (strstr(buffer, "->"))
	{
		ins.op = FM_REPLACE;
		ins.value = strtol(&buffer, &end, 10);
		ins.value2 = strtol(&end[2], &end, 10);
		printf("REPLACE %ld %ld\n", ins.value, ins.value2);
	}
	else
	{
		assert(strlen(buffer) > 0);
		ins.op = FM_APPEND;
		ins.value = strtol(&buffer, &end, 10);
		printf("APPEND %ld\n", ins.value);
	}

	return ins;
}

struct fancyMicrowave
{
	char buffer[1024];
};

FANCY_MICROWAVE* fm_Create()
{
	FANCY_MICROWAVE* self = calloc(1, sizeof(*self));
	if (self == NULL)
	{
		printf("Memory allocation failed.\n");
		return NULL;
	}
	return self;
}

void fm_Destroy(FANCY_MICROWAVE* self)
{
	assert(self);
	memset(self, 0, sizeof(FANCY_MICROWAVE));
	free(self);
}

void fm_Reset(FANCY_MICROWAVE* self)
{
	assert(self);
	memset(self->buffer, 0, sizeof(self->buffer));
	self->buffer[0] = '0';
}

void fm_Set(FANCY_MICROWAVE* self, long value)
{
	assert(self);
	memset(self->buffer, 0, sizeof(self->buffer));
	sprintf(self->buffer, "%ld", value);
}


long fm_Apply(FANCY_MICROWAVE* self, FM_INSTRUCTION ins)
{
	assert(self);

#ifdef P2
	char buffer_cpy[1024];
	memset(buffer_cpy, 0, sizeof(buffer_cpy));
	strcat(buffer_cpy, self->buffer);
#endif

	char* end;
	long value = 0;

	if (ins.op == FM_APPEND)
	{
		char buffer[32];
		sprintf(buffer, "%ld", ins.value);
		strcat(self->buffer, buffer);
	}
	else if (ins.op == FM_MULTIPLY)
	{
		value = strtol(self->buffer, &end, 10);
		value *= ins.value;
		memset(self->buffer, 0, sizeof(self->buffer));
		sprintf(self->buffer, "%ld", value);
	}
	else if (ins.op == FM_DIVIDE)
	{
		assert(ins.value != 0);
		value = strtol(self->buffer, &end, 10);
		value /= ins.value;
		memset(self->buffer, 0, sizeof(self->buffer));
		sprintf(self->buffer, "%ld", value);
	}
	else if (ins.op == FM_REPLACE)
	{		
		char to_replace[2];
		sprintf(to_replace, "%ld", ins.value);
		char with_value[2];
		sprintf(with_value, "%ld", ins.value2);

		char out_buffer[1024];
		memset(out_buffer, 0, sizeof(out_buffer));

		for (int c = 0; c < strlen(self->buffer); c++)
		{
			out_buffer[c] = self->buffer[c] == to_replace[0]
				? with_value[0]
				: self->buffer[c];
		}

		memset(self->buffer, 0, sizeof(self->buffer));
		strcat(self->buffer, out_buffer);
	}
	else if (ins.op == FM_OCTALIFY)
	{
		value = strtol(self->buffer, &end, 10);
		memset(self->buffer, 0, sizeof(self->buffer));
		sprintf(self->buffer, "%lo", value);
	}
	else if (ins.op == FM_BACKSPACE)
	{
		int len = strlen(self->buffer);
		if (len > 0)
		{
			self->buffer[len - 1] = 0;
		}
	}

#ifdef P2
	if (strlen(self->buffer) > 4)
	{
		memset(self->buffer, 0, sizeof(self->buffer));
		strcat(self->buffer, buffer_cpy);
	}
#endif

	return strlen(self->buffer) > 0 ? strtol(self->buffer, &end, 10) : 0;
}