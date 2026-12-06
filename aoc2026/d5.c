#include "day.h"
#ifdef D5

#include "std.h"
#include "filelib.h"
#include "fm.h"

#define BUFFER_SIZE 10000

static void add_result(long op_result, long *results, int *result_count)
{
	if (op_result <= 0) return;

	bool found = false;
	for (int r = 0; r < *result_count; r++)
	{
		if (results[r] == op_result)
		{
			found = true;
		}
	}

	if (!found)
	{
		results[*result_count] = op_result;
		*result_count = *result_count + 1;
	}

	assert(*result_count < BUFFER_SIZE);
}

static void find_mutations(
	FANCY_MICROWAVE* fm,
	FM_INSTRUCTION* instructions,
	int instruction_count,
	long* results,
	int* result_count,
	int start_idx)
{
	const int count = *result_count;
	for (int r = start_idx; r < count; r++)
	{
		for (int i = 0; i < instruction_count; i++)
		{
			fm_Set(fm, results[r]);
			long op_result = fm_Apply(fm, instructions[i]);
			add_result(op_result, results, result_count);
		}
	}

	// if we didn't find any new values then we're done...
	if (count == *result_count)
	{
		return;
	}

	// else we descend with the new values we added
	find_mutations(fm, instructions, instruction_count, results, result_count, count);
}

int main(int argc, char** argv)
{
	FILE_ALL_LINES* lines = flib_ReadAllLines("C:\\Users\\srako\\Desktop\\aoc2026\\inputs\\d5.txt");

	int line_count = flib_GetCount(lines);

	FM_INSTRUCTION instructions[16];
	memset(instructions, 0, sizeof(instructions));
	int instruction_count = 0;

	for (int l = 0; l < line_count; l++)
	{
		const char* line = flib_GetLine(lines, l);
		const int line_len = strlen(line);

		char* ins = strtok(line, " ");
		while (ins != NULL)
		{
			instructions[instruction_count] = fm_Parse(ins);
			instruction_count++;
			ins = strtok(NULL, " ");
		}
	}
	flib_Destroy(lines);

	long results[BUFFER_SIZE];
	memset(results, 0, sizeof(results));
	int result_count = 0;

	FANCY_MICROWAVE* fm = fm_Create();

#ifndef P2
	long op_result = 0;
	for (int i = 0; i < instruction_count; i++)
	for (int j = 0; j < instruction_count; j++)
	for (int k = 0; k < instruction_count; k++)
	{
		fm_Reset(fm);
		op_result = fm_Apply(fm, instructions[i]);
		add_result(op_result, results, &result_count);
		op_result = fm_Apply(fm, instructions[j]);
		add_result(op_result, results, &result_count);
		op_result = fm_Apply(fm, instructions[k]);
		add_result(op_result, results, &result_count);
	}
#else
	// Find all initial possible numbers with a single instruction.
	for (int i = 0; i < instruction_count; i++)
	{
		fm_Reset(fm);
		long op_result = fm_Apply(fm, instructions[i]);
		add_result(op_result, results, &result_count);
	}

	// recursively find single mutations that produce results we haven't found before
	find_mutations(fm, instructions, instruction_count, results, &result_count, 0);
#endif

	fm_Destroy(fm);

	long result = 0;
	for (int r = 0; r < result_count; r++)
	{
		printf("%ld\n", results[r]);
		result += results[r];
	}

	printf("Result: %ld\n", result);
}

#endif