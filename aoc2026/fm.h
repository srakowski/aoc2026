#ifndef _FM_H_
#define _FM_H_

typedef enum fmOperator {
	FM_NOOP = 0,
	FM_APPEND,
	FM_MULTIPLY,
	FM_DIVIDE,
	FM_REPLACE,
	FM_OCTALIFY,
	FM_BACKSPACE,
} FM_OPERATOR;

typedef struct fmInstruction {
	FM_OPERATOR op;
	long value;
	long value2;
} FM_INSTRUCTION;

FM_INSTRUCTION fm_Parse(const char *instruction);

typedef struct fancyMicrowave FANCY_MICROWAVE;
FANCY_MICROWAVE* fm_Create();
void fm_Destroy(FANCY_MICROWAVE* self);
void fm_Reset(FANCY_MICROWAVE* self);
void fm_Set(FANCY_MICROWAVE* self, long value);
long fm_Apply(FANCY_MICROWAVE* self, FM_INSTRUCTION instruction);

#define P2

#endif // !
