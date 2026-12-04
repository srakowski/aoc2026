#include "day.h"
#ifdef D4

#include "std.h"
#include "filelib.h"

static int solve(const char** line, const int line_len);

int main(int argc, char** argv)
{
	FILE_ALL_LINES* lines = flib_ReadAllLines("C:\\Users\\srako\\Desktop\\aoc2026\\inputs\\d4.txt");

	int result = 0;
	int line_count = flib_GetCount(lines);
	
	char p2_buffer[20001];
	memset(p2_buffer, 0, sizeof(p2_buffer));

	for (int l = 0; l < line_count; l++)
	{
		const char* line = flib_GetLine(lines, l);
		const int line_len = strlen(line);
		const solved = solve(line, line_len);
		result += solved;
		printf("%s\t%d\n", line, solved);

		strcat(p2_buffer, line);
	}
	flib_Destroy(lines);

	printf("Result P1: %d\n", result);

	const int p2_result = solve(p2_buffer, strlen(p2_buffer));
	printf("Result P2: %d\n", p2_result);
}

static int solve(const char* line, const int line_len)
{
	char template[200001];
	for (int chunk_sz = 1; chunk_sz < line_len; chunk_sz++)
	{
		memset(template, 0, sizeof(template));
		memcpy(template, line, chunk_sz);

		bool is_good = true;
		const chunks = (line_len / chunk_sz) + 1;
		for (int c = 0; c < chunks && is_good; c++)
		{
			const chunk_idx = c * chunk_sz;
			for (int cc = 0; cc < chunk_sz; cc++)
			{
				const int ci = chunk_idx + cc;
				if (ci >= line_len)
				{
					break;
				}

				char cat = line[ci];

				if (template[cc] == '?' && cat != '?')
				{
					template[cc] = cat;
					continue;
				}

				if (cat == '?' || cat == template[cc])
					continue;

				is_good = false;
				break;
			}
		}

		if (is_good)
		{
			return chunk_sz;
		}
	}

	return line_len;
}

#endif