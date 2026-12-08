#include "day.h"
#ifdef D6

#include "std.h"
#include "filelib.h"

#define MAX_NODES 3000
#define GRID_DIM 41

typedef struct {
	short pt;
	bool mapped;
	short edge_count;
	short edges[32];
} NODE;

static void add_edge(NODE* edges, int src, int dest)
{
	edges->pt = src;
	edges->edges[edges->edge_count] = dest;
	edges->edge_count++;
	assert(edges->edge_count <= 32);
}

static void find_distances(NODE* nodes, short from, short *distances, int distance, bool *visited)
{
	if (visited[from] == true)
		return;

	const NODE node = nodes[from];
	for (int e = 0; e < node.edge_count; e++)
	{
		short to = node.edges[e];
		short established_distances = distances[to];
		if ((established_distances != 0 && established_distances < distance) || to == from)
			continue;

		distances[to] = distance;
		find_distances(nodes, to, distances, distance + 1, visited);
	}

	visited[from] = true;
}

static void find_center(NODE* nodes, short from, short from1, short from2, short *path, int *path_count)
{
	const NODE from1_node = nodes[from1];
	const NODE from2_node = nodes[from2];

	// find the common node in from1 and from2 that's not from
	short other_nodes1[3] = { 0, 0, 0 };
	short other_nodes_cnt1 = 0;
	for (int n = 0; n < from1_node.edge_count; n++)
	{
		short e1 = from1_node.edges[n];
		if (e1 == from)
			continue;

		other_nodes1[other_nodes_cnt1] = e1;
		other_nodes_cnt1++;
	}

	short other_nodes2[3] = { 0, 0, 0 };
	short other_nodes_cnt2 = 0;
	for (int n = 0; n < from2_node.edge_count; n++)
	{
		short e2 = from2_node.edges[n];
		if (e2 == from)
			continue;

		other_nodes2[other_nodes_cnt2] = e2;
		other_nodes_cnt2++;
	}

	short common_node_idx = 0;
	for (int i = 0; i < 4 && common_node_idx == 0; i++)
	{
		if (other_nodes1[i] == 0)
			continue;

		for (int j = 0; j < 4 && common_node_idx == 0; j++)
		{
			if (other_nodes2[j] == 0)
				continue;

			if (other_nodes1[i] == other_nodes2[j])
			{
				common_node_idx = other_nodes1[i];
			}
		}
	}

	path[*path_count] = common_node_idx;
	*path_count = *path_count + 1;

	NODE common_node = nodes[common_node_idx];
	if (common_node.edge_count == 2) // found other corner
	{
		return;
	}
	else
	{	
		short next_sides[2] = { 0, 0 };
		short next_side_cnt = 0;
		for (int n = 0; n < common_node.edge_count; n++)
		{
			short edge_node = common_node.edges[n];
			if (edge_node != from1 && edge_node != from2)
			{
				next_sides[next_side_cnt] = edge_node;
				next_side_cnt++;
			}
		}

		find_center(nodes, common_node_idx, next_sides[0], next_sides[1], path, path_count);
	}
}

static void measure(NODE* nodes, short corner, int i)
{
	NODE corner_node = nodes[corner];
	nodes[corner].pt = 0;
	int width = 0;
	NODE* current_node = &nodes[corner_node.edges[i]];
	current_node->pt = 0;
	while (current_node->edge_count == 3)
	{
		width++;
		for (int i = 0; i < current_node->edge_count; i++)
		{
			NODE* next_node = &nodes[current_node->edges[i]];
			if (next_node->pt == 0 || next_node->edge_count == 4) continue;
			current_node = next_node;
			current_node->pt = 0;
			break;
		}
	}
	// printf("%d\n", width);
}

static NODE* find_next_node(NODE* nodes, NODE *node, int with_paths, int min_edges)
{
	NODE* next_node = NULL;
	for (int e = 0; e < node->edge_count; e++)
	{
		short next_node_id = node->edges[e];
		next_node = &nodes[next_node_id];
		if (next_node->mapped == true)
		{
			next_node = NULL;
			continue; // skip already mapped
		}

		if (min_edges > 0 && next_node->edge_count != min_edges)
		{
			next_node = NULL;
			continue;
		}

		int paths = 0;
		for (int e2 = 0; e2 < next_node->edge_count; e2++)
		{
			if (nodes[next_node->edges[e2]].mapped == true) continue;
			paths++;
		}

		if (paths > with_paths)
			continue;

		break;
	}
	assert(next_node);
	return next_node;
}

static void fill_in(short grid[42][42], NODE* nodes, short node_id, int row, int col)
{
	if (col == 0)
	{
		// printf("\n%d: ", row);
	}

	grid[row][col] = node_id;
	NODE *node = &nodes[node_id];
	node->mapped = true; // mark mapped clearing id
	//printf("%04d-", node_id);

	// FILL IN THIS ROW
	int next_col = col + 1;
	if (next_col < GRID_DIM) // UNTIL WE REACH THE END OF THE ROW
	{
		/*
			Starting from
			0-A-D-F
			| | | |
			B-C-E-G
			| | | |
			H-I-J-K
			We have A or B it doesn't matter which one, they both have 2 paths away which we must check, but
			assume we land on A the next recursive call brings us to... 
			0-0-D-F
			| | | |
			B-C-E-G
			| | | |
			H-I-J-K
			now D or C are next, D will have 2 non pt==0 node, C will have 3 so we just always just find
			one with 2 paths away until we get to F

			// Once we reach D, F will have only 1 path with pt != 0, we we need to find
			// the one with 1 valid path
		*/

		int sides = ((row > 0 && row < GRID_DIM - 1 && col == 0) || row == GRID_DIM - 2) && col < GRID_DIM - 2 ? 4 : 0;
		NODE* next_node = find_next_node(nodes, node, next_col == GRID_DIM - 1 || row == GRID_DIM - 1 ? 1 : 2, sides);
		fill_in(grid, nodes, next_node->pt, row, next_col);
	}
	
	// IF AT THE END OF THE ROW, POP THE STACK BACK TO THE 0 COL

	// GO TO THE NEXT ROW AND REPEAT
	/* 
		We're back at the first col of this row..
		0-0-0-0
		| | | |
		B-C-E-G
		| | | |
		H-I-J-K
		| |
		L-M
		So the node we started on should only have 1 node, B, with 2 paths out where pt != 0
		unless we're at H (GRID_DIM - 1) where we'll have to find the node with only 1..

		But both H and C will have 2, so on the first 1 we need to find the one with 4 edges...
	*/

	//int next_row = row + 1;
	//while (next_row < GRID_DIM)
	//{
	//	NODE* next_node = find_next_node(nodes, node, next_row == GRID_DIM - 1 ? 1 : 2, 0);
	//	fill_in(grid, nodes, next_node->pt, next_row, col);
	//	next_row++;
	//	printf("\n");
	//}
}

int main(int argc, char** argv)
{
	NODE *nodes = calloc(MAX_NODES, sizeof(NODE));

	FILE_ALL_LINES* lines = flib_ReadAllLines("C:\\Users\\srako\\Desktop\\aoc2026\\inputs\\d6.txt");
	int line_count = flib_GetCount(lines);
	for (int l = 0; l < line_count; l++)
	{
		const char* line = flib_GetLine(lines, l);
		const int line_len = strlen(line);

		char* end;
		short p1 = strtol(line, &end, 10);
		if (p1 == 0)
		{
			// printf("1. %s", line);
			assert(false);
		}
		end += 1;

		for (;;)
		{
			char* next_end;
			short p2 = strtol(end, &next_end, 10);
			if (end == next_end)
			{
				break;
			}
			else
			{
				assert(p2 != 0);
				add_edge(&nodes[p1], p1, p2);
				add_edge(&nodes[p2], p2, p1);
			}
			end = next_end + 1;
		}

	}
	flib_Destroy(lines);

	//short corner = 0;
	//for (int n = 0; n < MAX_NODES; n++)
	//{
	//	NODE cn = nodes[n];
	//	if (cn.pt == 0)
	//		continue;

	//	if (cn.edge_count == 2)
	//	{
	//		corner = cn.pt;
	//		break;
	//	}
	//}

	//measure(nodes, corner, 0);
	//measure(nodes, corner, 1);

	short total = 0;
	short counts[3] = {0, 0, 0};
	short corners[4];
	short counts2[MAX_NODES];
	memset(counts2, 0, sizeof(counts2));
	memset(corners, 0, sizeof(corners));
	int corner_count = 0;
	for (int n = 0; n < MAX_NODES; n++)
	{
		NODE cn = nodes[n];
		if (cn.pt == 0)
			continue;

		counts2[n]++;
		for (int c = 0; c < cn.edge_count; c++)
		{
			counts2[cn.edges[c]]++;
		}

		counts[0] += cn.edge_count == 2 ? 1 : 0;
		counts[1] += cn.edge_count == 3 ? 1 : 0;
		counts[2] += cn.edge_count == 4 ? 1 : 0;
		assert(cn.edge_count < 5);
		assert(cn.edge_count > 0);

		if (cn.edge_count == 2)
		{
			corners[corner_count] = n;
			corner_count++;
			printf("%d:%d\n", n, nodes[n].edge_count);
		}
		total++;
	}

	printf("C: %d, S: %d, M: %d T:%d\n", counts[0], counts[1], counts[2], total);

	for (int n = 0; n < MAX_NODES; n++)
	{
		int cn = counts2[n];
		if (cn == 0)
			continue;

		// printf("%d:%d\n", n, counts2[n]);
		int i = counts2[n];
		assert(i == 5 || i == 4 || i == 3);
	}

	// start at first corner 
	const int fc = corners[0];
	const NODE fc_node = nodes[fc];
	short path[4000];
	memset(path, 0, sizeof(path));
	path[0] = fc;
	int path_count = 1;
	find_center(nodes, fc, fc_node.edges[0], fc_node.edges[1], path, &path_count);
	int index_of_center = (path_count / 2);
	printf("Result: %d\n", path[index_of_center]);


	// I checked the thing is 42x42, so we'll need to track on a grid that size
	for (int corn = 0; corn < 4; corn++)
	{
		for (int n = 0; n < MAX_NODES; n++)
			nodes[n].mapped = false;

		short grid[42][42];
		memset(grid, 0, sizeof(grid));
		int row = 0;
		NODE* next_node = &nodes[corners[corn]];
		while (true)
		{
			fill_in(grid, nodes, next_node->pt, row, 0);
			if (row == GRID_DIM - 1)
			{
				break;
			}
			next_node = find_next_node(nodes, next_node, row == GRID_DIM - 1 ? 1 : 2, 0);
			row++;
		}

		printf("%d\n", corners[corn]);
		for (int y = 0; y < GRID_DIM; y++)
			for (int x = 0; x < GRID_DIM; x++)
			{
				switch (grid[y][x])
				{
				case 1:
					printf("1: (%d,%d)\n", 26 + x, 60 - y);
					break;
				case 2:
					printf("2: (%d,%d)\n", 26 + x, 60 - y);
					break;
				case 3:
					printf("3: (%d,%d)\n", 26 + x, 60 - y);
					break;
				case 2026:
					printf("2026: (%d,%d)\n", 26 + x, 60 - y);
					break;
				}
			}
	}


#ifdef COMPLETELY_WRONG_WAY
	int result = 0;
	int result_max = INT_MAX;

	int max_distances[MAX_NODES];
	memset(max_distances, 0, sizeof(max_distances));

	for (int n = 0; n < MAX_NODES; n++)
	{
		if (nodes[n].pt == 0)
			continue;

		//printf("NODE %d\n", n);
		//printf("----------------\n", n);

		short* distances = calloc(MAX_NODES, sizeof(short));
		bool* visited = calloc(MAX_NODES, sizeof(bool));
		find_distances(nodes, n, distances, 1, visited);

		for (int i = 0; i < MAX_NODES; i++)
		{
			if (distances[i] <= 0 || i == n)
				continue;

			// printf("%d->%d\t%d\n", n, i, distances[i]);
		}
		
		for (int i = 0; i < MAX_NODES; i++)
		{
			int distance = distances[i];
			if (distance == 0)
				continue;

			if (distance > max_distances[n])
				max_distances[n] = distance;
		}

		// printf("----------------\n\n", n);

		free(distances);
		free(visited);
	}

	for (int i = 0; i < MAX_NODES; i++)
	{
		if (max_distances[i] == 0)
			continue;

		if (max_distances[i] < result_max)
		{
			result = i;
			result_max = max_distances[i];
		}
	}

	printf("Result: %d\n", result);
#endif
	
	free(nodes);
}

#endif