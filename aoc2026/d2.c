#include "day.h"
#ifdef D2

#include "std.h"

static int map(char c);

int main(int argc, char** argv)
{
	FILE* input = fopen("C:\\Users\\srako\\Desktop\\aoc2026\\inputs\\d2.txt", "r");
	if (!input)
	{
		printf("Failed to read input file.");
		return EXIT_FAILURE;
	}

#ifdef P1

	int distance = 0;
	char curr = map('r');
	char nextc = getc(input);
	while (nextc != EOF)
	{
		char next = map(nextc);
		if (next == 0)
		{
			nextc = getc(input);
			continue;
		}

		distance += next <= curr ? (next + 6) - curr : next - curr;

		curr = next;
		nextc = getc(input);
	}
	printf("Result: %d\n", distance);

#else

	int roygbv[6] = {1, 0, 0, 0, 0, 0};
	char nextc = getc(input);
	while (nextc != EOF)
	{
		char next = map(nextc);
		if (next == 0)
		{
			nextc = getc(input);
			continue;
		}
		roygbv[next - 1]++;
		nextc = getc(input);
	}

	int curr = -1;
	int distance = 0;
	for (int next = 6; next > 0; next--)
	{
		int nexti = next % 6;
		int cnt = roygbv[nexti];
		if (cnt == 0) continue;

		distance += (cnt - 1) * 6;

		if (curr >= 0)
		{
			distance += (next + 6) - curr;
		}
		curr = next;
	}
	printf("Result: %d\n", distance);

#endif

	fclose(input);
	return EXIT_SUCCESS;
}

static int map(char c)
{
	if (c == 'r') return 1;
	if (c == 'o') return 2;
	if (c == 'y') return 3;
	if (c == 'g') return 4;
	if (c == 'b') return 5;
	if (c == 'v') return 6;
	return 0;
}

#endif