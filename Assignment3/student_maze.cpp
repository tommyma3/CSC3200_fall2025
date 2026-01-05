#include "maze.h"

void search_maze(maze_t const& maze, maze_pos start, maze_pos end, std::stack<maze_pos>& stack, visited_t& visited) {
    stack.push(start);
    visited[start.x][start.y] = true;
    
    while (!stack.empty()) {
        maze_pos current = stack.top();
        stack.pop();
        
        if (current == end) {
            return;
        }

        maze_pos up(current.x, current.y - 1);
        maze_pos right(current.x + 1, current.y);
        maze_pos down(current.x, current.y + 1);
        maze_pos left(current.x - 1, current.y);
        std::vector<maze_pos> neighbor;

        if (up.y >= 0 && maze[up.x][up.y] != maze_cell::wall) {
            neighbor.push_back(up);
        } 
        if (right.x < maze.size() && maze[right.x][right.y] != maze_cell::wall) {
            neighbor.push_back(right);
        } 
        if (down.y <= maze[down.x].size() && maze[down.x][down.y] != maze_cell::wall) {
            neighbor.push_back(down);
        } 
        if (left.x >= 0 && maze[left.x][left.y] != maze_cell::wall) {
            neighbor.push_back(left);
        } 
                
        if (!neighbor.empty()) {
            for (maze_pos p : neighbor) {
                if (!visited[p.x][p.y]) {
                    visited[p.x][p.y] = true;
                    stack.push(p);
                }
            }
        }
    }
}
