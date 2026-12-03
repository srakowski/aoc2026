#include "day.h"
#ifdef D3

#include "std.h"
#include "filelib.h"

static int map(char c);

int main(int argc, char** argv)
{
	FILE_ALL_LINES* lines = flib_ReadAllLines("C:\\Users\\srako\\Desktop\\aoc2026\\inputs\\test.txt");

	int count = flib_GetCount(lines);
	for (int i = 0; i < count; i++)
	{
		printf("LINE %d: \"%s\"\n", i, flib_GetLine(lines, i));
	}

	flib_Destroy(lines);
}

#endif