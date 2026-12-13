#include <stdio.h>
#include <unistd.h>

#include "defs.h"
#include "types.h"

int jobCount = -1;

void createGlider(Cell cells[ROWS][COLS], int x, int y)
{
		cells[y - 1][x].state 			= Alive;
		cells[y][x + 1].state 			= Alive;
		cells[y + 1][x].state 			= Alive;
		cells[y + 1][x + 1].state 		= Alive;
		cells[y + 1][x - 1].state 		= Alive;
}
int main(void) {

	useconds_t micro_s = 250000; // 500ms delay per frame
	createGlider(cells, 5, 5);
	
	printf("\e[2J");
	while(1)  
	{
		perform_jobs();
		update();
		draw();
		usleep(micro_s);
	}
	return 0;
}

void draw(void)
{
	for (int y = 0; y < ROWS; y++)
	{
		for (int x = 0; x < COLS; x++)
		{
			Cell cell = cells[y][x];
			printf("\e[%d;%dH", y, x);
			if(cell.state == Alive)
				printf("1");
			else
				printf(".");
		}
		putchar('\n');
	}

}

void update(void) {
	for(int y = 0; y < ROWS; y++) {
		for(int x = 0; x < COLS; x++) {
			Cell *cell = (Cell*) &cells[y][x];
			cell->alive_neighbours = alive_neighbours(x, y);
			create_job_for(cell, x, y);
		} 
	}
}

void create_job_for(Cell *cell,int x, int y) {
	CellJob job = {x, y};
	if(cell->state == Alive) {
		if(cell->alive_neighbours < 2 || cell->alive_neighbours > 3) {
				job.job = Kill,
				insert_job(job);
		}
			
	} 
	else if(cell->alive_neighbours == 3) {
				job.job = Birth,
				insert_job(job);
	}
	
}
void perform_jobs(void) {
	while(jobCount >= 0) {
		CellJob job = jobs[jobCount--];
		if(job.job == Kill) {
			cells[job.y][job.x].state = Dead;	
		} else {
			cells[job.y][job.x].state = Alive;	
		}
	}

}
int alive_neighbours(int x, int y) {
	int count = 0;

	if(validate_position_and_status(y - 1, x - 1))
	{
		count++;
	}
	if(validate_position_and_status(y - 1, x))
	{
		count++;
	}
	if(validate_position_and_status(y - 1, x + 1))
	{
		count++;
	}
	if(validate_position_and_status(y, x - 1))
	{
		count++;
	}
	if(validate_position_and_status(y, x + 1))
	{
		count++;
	}
	if(validate_position_and_status(y + 1, x - 1))
	{
		count++;
	}
	if(validate_position_and_status(y + 1, x))
	{
		count++;
	}
	if(validate_position_and_status(y + 1, x + 1))
	{
		count++;
	}
	
	return count;
}

void insert_job(CellJob job) {
	jobs[++jobCount] = job;
}

int is_within_bounds(int x, int y) {
	if(0 <= x && x < COLS)
		if(0 <= y && y < ROWS)
			return 1;
	return 0;
}

int validate_position_and_status(int y, int x)
{
	if(is_within_bounds(x, y))
		if(cells[y][x].state == Alive)
			return 1;
	return 0;
}
