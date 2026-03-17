#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

using Position = pair<int, int>;

// Get valid neighbors (up, down, left, right)
vector<Position> get_neighbors(Position pos, const vector<vector<int>>& maze) {
    vector<Position> neighbors;
    int r = pos.first, c = pos.second;
    int rows = maze.size(), cols = maze[0].size();
    int dr[] = {-1, 1, 0, 0}; // directions
    int dc[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i) {
        int nr = r + dr[i], nc = c + dc[i];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && maze[nr][nc] == 0)
            neighbors.emplace_back(nr, nc);
    }
    return neighbors;
}

// Breadth-First Search to find shortest path
vector<Position> bfs(const vector<vector<int>>& maze, Position start, Position end) {
    int rows = maze.size(), cols = maze[0].size();
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    vector<vector<Position>> parent(rows, vector<Position>(cols, {-1, -1}));

    queue<Position> q;
    q.push(start);
    visited[start.first][start.second] = true;

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        if (make_pair(r, c) == end) break;

        for (auto [nr, nc] : get_neighbors({r, c}, maze)) {
            if (!visited[nr][nc]) {
                visited[nr][nc] = true;
                parent[nr][nc] = {r, c};
                q.push({nr, nc});
            }
        }
    }

    // Reconstruct path
    vector<Position> path;
    for (Position at = end; at != make_pair(-1, -1); at = parent[at.first][at.second])
        path.push_back(at);

    reverse(path.begin(), path.end());
    if (path.front() != start) return {}; // No path found
    return path;
}

int main() {
    int rows, cols;
    cin >> rows >> cols;

    vector<vector<int>> maze(rows, vector<int>(cols));
    for (auto& row : maze)
        for (int& cell : row)
            cin >> cell;

    Position start = {0, 0}, end = {rows - 1, cols - 1};
    vector<Position> path = bfs(maze, start, end);

    for (auto [r, c] : path)
        cout << r << " " << c << endl;

    return 0;
}
