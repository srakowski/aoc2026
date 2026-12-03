#include "day.h"
#ifdef D1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	int id;
	int count;
} ID_COUNT;

static int id_count_CompareDesc(const ID_COUNT* a, const ID_COUNT* b)
{
	if (a->count > b->count) return -1;
	if (a->count < b->count) return 1;
	return 0;
}

// p2
static int id_count_Compare(const ID_COUNT* a, const ID_COUNT* b)
{
	if (a->count < b->count) return -1;
	if (a->count > b->count) return 1;
	return 0;
}

int main(int argc, char** argv)
{
	// File only contains 3 digit numbers
	int counts[1000];
	memset(counts, 0, sizeof(counts));

	FILE* input = fopen("C:\\Users\\srako\\Desktop\\aoc2026\\inputs\\d1.txt", "r");
	if (!input) return EXIT_FAILURE;

	char line[16];
	memset(line, 0, sizeof(line));
	while (fgets(line, sizeof(line), input) != NULL)
	{
		int value = 0;
		sscanf(line, "%u", &value);
		counts[value]++;
		memset(line, 0, sizeof(line));
	}
	fclose(input);

	int vals_count = 0;
	ID_COUNT vals[1000];
	memset(vals, 0, sizeof(vals));
	for (int i = 0; i < 1000; i++)
	{
		if (counts[i] <= 0)
			continue;

		vals[vals_count].id = i;
		vals[vals_count].count = counts[i];
		vals_count++;
	}

	// qsort(vals, vals_count, sizeof(ID_COUNT), id_count_CompareDesc);
	qsort(vals, vals_count, sizeof(ID_COUNT), id_count_Compare);

	printf("%d", vals[0].id * vals[1].id * vals[2].id);

	return EXIT_SUCCESS;
}

#endif