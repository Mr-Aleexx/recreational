#include <array>
#include <iostream>
#include <ncurses.h>
#include <ncursesw/ncurses.h>

std::array<std::array<int, 10>, 10> grid;

void init_ncurses()
{
	initscr();
	noecho();
	cbreak();
}

int main(int ac, char *av[])
{
	init_ncurses();
	for (int x = 0 ; x < (int)grid.size() ; x++)
	{
		for (int y = 0 ; y < (int)grid[x].size() ; y++)
			grid[x][y] = '█';
	}
	while(true)
	{
		for (int x = 0 ; x < (int)grid.size() ; x++)
		{
			for (int y = 0 ; y < (int)grid[x].size() ; y++)
				mvaddch(y, x, grid[x][y]);
		}
		refresh();
	}
	endwin();
	return 0;
}
