/* Your code here! */

#include "maze.h"
#include "dsets.h"
#include <queue>
#include <cstdlib>
#include <algorithm>

SquareMaze::SquareMaze() {
    width_ = 0;
    height_ = 0;
}

void SquareMaze::makeMaze(int width, int height) {
    width_ = width;
    height_ = height;
    int size = width_ * height_;
    
    // clear and initialize walls
    rightWalls.assign(size, true);
    downWalls.assign(size, true);
    
    DisjointSets dset;
    dset.addElements(size);
    
    int wallsRemoved = 0;
    while (wallsRemoved < size - 1) {
        int x = std::rand() % width_;
        int y = std::rand() % height_;
        int cell = y * width_ + x;
        
        // randomly pick right (0) or down (1) wall
        bool removeRight = (std::rand() % 2 == 0);
        
        if (removeRight) {
            if (x < width_ - 1 && rightWalls[cell]) {
                int rightCell = cell + 1;
                if (dset.find(cell) != dset.find(rightCell)) {
                    rightWalls[cell] = false;
                    dset.setUnion(cell, rightCell);
                    wallsRemoved++;
                }
            }
        } else {
            if (y < height_ - 1 && downWalls[cell]) {
                int downCell = cell + width_;
                if (dset.find(cell) != dset.find(downCell)) {
                    downWalls[cell] = false;
                    dset.setUnion(cell, downCell);
                    wallsRemoved++;
                }
            }
        }
    }
}

bool SquareMaze::canTravel(int x, int y, Direction dir) const {
    if (dir == RIGHT) {
        return (x < width_ - 1) && !rightWalls[y * width_ + x];
    } else if (dir == DOWN) {
        return (y < height_ - 1) && !downWalls[y * width_ + x];
    } else if (dir == LEFT) {
        return (x > 0) && !rightWalls[y * width_ + (x - 1)];
    } else if (dir == UP) {
        return (y > 0) && !downWalls[(y - 1) * width_ + x];
    }
    return false;
}

void SquareMaze::setWall(int x, int y, Direction dir, bool exists) {
    if (dir == RIGHT) {
        rightWalls[y * width_ + x] = exists;
    } else if (dir == DOWN) {
        downWalls[y * width_ + x] = exists;
    }
}

std::vector<Direction> SquareMaze::solveMaze(int startX) {
    std::vector<int> distance(width_ * height_, -1);
    std::vector<int> parent(width_ * height_, -1);
    std::vector<Direction> move(width_ * height_);
    
    std::queue<int> q;
    int startCell = startX; // Starts at (startX, 0)
    q.push(startCell);
    distance[startCell] = 0;
    
    // bfs algorithm
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        int x = curr % width_;
        int y = curr / width_;
        
        if (canTravel(x, y, RIGHT) && distance[curr + 1] < 0) {
            distance[curr + 1] = distance[curr] + 1;
            parent[curr + 1] = curr;
            move[curr + 1] = RIGHT;
            q.push(curr + 1);
        }
        if (canTravel(x, y, DOWN) && distance[curr + width_] < 0) {
            distance[curr + width_] = distance[curr] + 1;
            parent[curr + width_] = curr;
            move[curr + width_] = DOWN;
            q.push(curr + width_);
        }
        if (canTravel(x, y, LEFT) && distance[curr - 1] < 0) {
            distance[curr - 1] = distance[curr] + 1;
            parent[curr - 1] = curr;
            move[curr - 1] = LEFT;
            q.push(curr - 1);
        }
        if (canTravel(x, y, UP) && distance[curr - width_] < 0) {
            distance[curr - width_] = distance[curr] + 1;
            parent[curr - width_] = curr;
            move[curr - width_] = UP;
            q.push(curr - width_);
        }
    }
    
    // find the destination on the bottom row (maximum y coordinate)
    int maxDist = -1; // default
    int destCell = -1;
    for (int x = 0; x < width_; x++) {
        int cell = (height_ - 1) * width_ + x;
        if (distance[cell] > maxDist) {
            maxDist = distance[cell];
            destCell = cell;
        }
    }
    
    // backtrack to build the path vector
    std::vector<Direction> path;
    int curr = destCell;
    while (curr != startCell) {
        path.push_back(move[curr]);
        curr = parent[curr];
    }
    std::reverse(path.begin(), path.end());
    
    return path;
}

cs225::PNG* SquareMaze::drawMaze(int start) const {
    cs225::PNG* png = new cs225::PNG(width_ * 10 + 1, height_ * 10 + 1);
    for (unsigned i = 0; i < png->width(); i++) {
        if (i < (unsigned)(start * 10 + 1) || i > (unsigned)((start + 1) * 10 - 1)) {
            png->getPixel(i, 0).l = 0; 
        }
    }

    for (unsigned j = 0; j < png->height(); j++) {
        png->getPixel(0, j).l = 0;
    }
    
    for (int x = 0; x < width_; x++) {
        for (int y = 0; y < height_; y++) {
            if (rightWalls[y * width_ + x]) {
                for (int k = 0; k <= 10; k++) {
                    png->getPixel((x + 1) * 10, y * 10 + k).l = 0;
                }
            }
            if (downWalls[y * width_ + x]) {
                for (int k = 0; k <= 10; k++) {
                    png->getPixel(x * 10 + k, (y + 1) * 10).l = 0;
                }
            }
        }
    }
    
    return png;
}

cs225::PNG* SquareMaze::drawMazeWithSolution(int start) {
    cs225::PNG* png = drawMaze(start);
    std::vector<Direction> path = solveMaze(start);
    
    int x = start;
    int y = 0;
    
    // Draw the red solution path
    for (Direction d : path) {
        if (d == RIGHT) {
            for (int k = 0; k <= 10; k++) {
                cs225::HSLAPixel& p = png->getPixel(x * 10 + 5 + k, y * 10 + 5);
                p.h = 0; p.s = 1; p.l = 0.5; p.a = 1;
            }
            x++;
        } else if (d == DOWN) {
            for (int k = 0; k <= 10; k++) {
                cs225::HSLAPixel& p = png->getPixel(x * 10 + 5, y * 10 + 5 + k);
                p.h = 0; p.s = 1; p.l = 0.5; p.a = 1;
            }
            y++;
        } else if (d == LEFT) {
            for (int k = 0; k <= 10; k++) {
                cs225::HSLAPixel& p = png->getPixel(x * 10 + 5 - k, y * 10 + 5);
                p.h = 0; p.s = 1; p.l = 0.5; p.a = 1;
            }
            x--;
        } else if (d == UP) {
            for (int k = 0; k <= 10; k++) {
                cs225::HSLAPixel& p = png->getPixel(x * 10 + 5, y * 10 + 5 - k);
                p.h = 0; p.s = 1; p.l = 0.5; p.a = 1;
            }
            y--;
        }
    }
    
    for (int k = 1; k <= 9; k++) {
        cs225::HSLAPixel& p = png->getPixel(x * 10 + k, (y + 1) * 10);
        p.l = 1; 
    }
    
    return png;
}