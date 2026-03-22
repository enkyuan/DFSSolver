// ***
// *** You MUST modify this file
// ***

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include "solver.h"
#include "path.h"
#include "mazehelper.h"
#include "maze.h"

char * solveMaze(Maze * m) {
    //An obvious upper bound on the size of the solution path is the number
    //of squares in the maze + 1 (to account for the '\0'). You could make
    //this a tighter bound by accounting for how many walls there are, but
    //this approach is good enough!
	char * retval = malloc(sizeof(char) * ((m->width * m->height) + 1));

	MazePos mp = {.xpos = m->start.xpos, .ypos = m->start.ypos};
	if (!depthFirstSolve(m, mp, retval, 0)) {
		free(retval);
		return NULL;
		fprintf(stderr, "No solution found!\n");
	} else {
		printf("Solution found: %s\n", retval);
	}
	
	return retval;
}

bool depthFirstSolve(Maze * m, MazePos curpos, char * path, int step) {
	//FILL IN YOUR CODE HERE
	if (curpos.xpos < 0 || curpos.xpos >= m->width || 
		curpos.ypos < 0 || curpos.ypos >= m->height) 
	{
		return false;		
	}
	
	if (m->maze[curpos.ypos][curpos.xpos].type == WALL || m->maze[curpos.ypos][curpos.xpos].visited == true) 
	{
		return false;
	}

	if (m->maze[curpos.ypos][curpos.xpos].type == END) 
	{
        path[step] = '\0'; 
        return true;
    }

	m->maze[curpos.ypos][curpos.xpos].visited = true;

    MazePos nextPos = { .xpos = curpos.xpos, .ypos = curpos.ypos - 1 };
    if (depthFirstSolve(m, nextPos, path, step + 1)) {
        path[step] = NORTH;
        return true;
    }

    nextPos.ypos = curpos.ypos + 1;
    if (depthFirstSolve(m, nextPos, path, step + 1)) {
        path[step] = SOUTH;
        return true;
    }

    nextPos.ypos = curpos.ypos; 
    nextPos.xpos = curpos.xpos + 1;
    if (depthFirstSolve(m, nextPos, path, step + 1)) {
        path[step] = EAST;
        return true;
    }

    nextPos.xpos = curpos.xpos - 1;
    if (depthFirstSolve(m, nextPos, path, step + 1)) {
        path[step] = WEST;
        return true;
    }

	return false;
}

