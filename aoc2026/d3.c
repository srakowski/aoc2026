#include "day.h"
#ifdef D3

#include "std.h"
#include "filelib.h"

// File has is 141x141 forest dim
#define FOREST_DIM 141
#define P2

static int find_square_count(const bool forest[FOREST_DIM][FOREST_DIM], int r, int c);

int main(int argc, char** argv)
{
	bool forest[FOREST_DIM][FOREST_DIM];
	memset(forest, 0, sizeof(forest));

	FILE_ALL_LINES* lines = flib_ReadAllLines("C:\\Users\\srako\\Desktop\\aoc2026\\inputs\\d3.txt");

	int count = flib_GetCount(lines);
	assert(count == FOREST_DIM);
	for (int r = 0; r < count; r++)
	{
		const char* line = flib_GetLine(lines, r);
		const line_len = strlen(line);
		assert(line_len == FOREST_DIM);
		for (int c = 0; c < line_len; c++)
		{
			forest[r][c] = line[c] == '#';
		}
	}
	flib_Destroy(lines);

	int total = 0;
	for (int r = 0; r < FOREST_DIM - 1; r++)
	{
		for (int c = 0; c < FOREST_DIM - 1; c++)
		{
			if (!forest[r][c]) continue;
			total += find_square_count(forest, r, c);
		}
	}

	printf("Squares: %d\n", total);
}

static bool out_of_bounds(int r, int c)
{
	return r < 0 || r >= FOREST_DIM || c < 0 || c >= FOREST_DIM;
}

static int find_square_count(const bool forest[FOREST_DIM][FOREST_DIM], int r, int c)
{
	int count = 0;

	const int max_possible_side_len = FOREST_DIM - ((r > c ? r : c) + 1);
	for (int side_len = 1; side_len <= max_possible_side_len; side_len++)
	{
		if (forest[r + side_len][c] &&
			forest[r][c + side_len] &&
			forest[r + side_len][c + side_len])
		{
			count++;
		}
	}

#ifdef P2
	for (int dist = 2; dist < FOREST_DIM; dist++)
	{
		for (int rd = 1; rd < dist; rd++)
		{
			int cd = dist - rd;

			int p2r = r + rd;
			int p2c = c + cd;

			int p3r = p2r + cd;
			int p3c = p2c - rd;

			int p4r = p3r - rd;
			int p4c = p3c - cd;

			if (out_of_bounds(p2r, p2c) ||
				out_of_bounds(p3r, p3c) ||
				out_of_bounds(p4r, p4c))
			{
				continue;
			}

			if (forest[p2r][p2c] && forest[p3r][p3c] && forest[p4r][p4c])
			{
				count++;
			}
		}
	}
#endif

	return count;
}

#endif