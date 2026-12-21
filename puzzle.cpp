#include "puzzle.h"
#include <algorithm> 
#include <cmath>     
#include <functional>
#include <map>
#include <queue>
#include <set>

PuzzleState::PuzzleState() {
    ps_ = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 0};
}

PuzzleState::PuzzleState(const std::array<char, 16> state) {
    ps_ = state;
}

std::array<char, 16> PuzzleState::asArray() const {
    return ps_;
}

// Added missing equality operators
bool PuzzleState::operator==(const PuzzleState &rhs) const {
    return ps_ == rhs.ps_;
}

bool PuzzleState::operator!=(const PuzzleState &rhs) const {
    return ps_ != rhs.ps_;
}

bool PuzzleState::operator<(const PuzzleState &rhs) const {
    return ps_ < rhs.ps_; 
}

PuzzleState PuzzleState::getNeighbor(Direction direction) const {
    std::array<char, 16> next_state = ps_;
    
    // Find the empty space (0)
    auto it = std::find(next_state.begin(), next_state.end(), 0);
    int zero_idx = std::distance(next_state.begin(), it);
    
    int row = zero_idx / 4;
    int col = zero_idx % 4;
    int next_row = row;
    int next_col = col;

    // moving a tile UP means the empty space (0) moves DOWN, etc.
    if (direction == Direction::UP) next_row++; 
    else if (direction == Direction::DOWN) next_row--;
    else if (direction == Direction::LEFT) next_col++;
    else if (direction == Direction::RIGHT) next_col--;

    if (next_row < 0 || next_row > 3 || next_col < 0 || next_col > 3) {
        return PuzzleState({0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0});
    }

    int next_idx = next_row * 4 + next_col;
    std::swap(next_state[zero_idx], next_state[next_idx]);
    
    return PuzzleState(next_state);
}

std::vector<PuzzleState> PuzzleState::getNeighbors() const {
    std::vector<PuzzleState> neighbors_;
    std::array<Direction, 4> dirs = {Direction::UP, Direction::DOWN, Direction::LEFT, Direction::RIGHT};
    PuzzleState invalid_state({0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0});
    
    for (Direction d : dirs) {
        PuzzleState neighbor = getNeighbor(d);
        if (neighbor != invalid_state) {
            neighbors_.push_back(neighbor);
        }
    }
    return neighbors_;
}

int PuzzleState::manhattanDistance(const PuzzleState desiredState) const {
    std::array<char, 16> des = desiredState.asArray();
    int manhattan_dist = 0;
        for (unsigned int i = 1; i < 16; ++i) { 
        auto it = std::find(std::begin(ps_), std::end(ps_), i);
        int idx = std::distance(std::begin(ps_), it);
        
        auto des_it = std::find(std::begin(des), std::end(des), i);
        int des_idx = std::distance(std::begin(des), des_it);
        
        int x = idx % 4;
        int y = idx / 4;
        int des_x = des_idx % 4;
        int des_y = des_idx / 4;
        
        int dist = std::abs(des_x - x) + std::abs(des_y - y);
        manhattan_dist += dist; 
    }
    
    return manhattan_dist; 
}

std::vector<PuzzleState> solveBFS(const PuzzleState &startState, const PuzzleState &desiredState, size_t *iterations) {
    // TODO for Part 2. Returning empty vector for now so it compiles.
    size_t iter = 0;
    std::queue<PuzzleState> q;
    std::map<PuzzleState, PuzzleState> parent;

    q.push(startState);
    parent[startState] = startState;

    while (!q.empty()) {
        PuzzleState curr = q.front();
        q.pop();
        iter++;

        if (curr == desiredState) {
            if (iterations != nullptr) {
                *iterations = iter;
            }
            std::vector<PuzzleState> path;
            while (curr != startState) {
                path.push_back(curr);
                curr = parent[curr];
            }
            path.push_back(startState);
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const PuzzleState &neighbor : curr.getNeighbors()) {
            if (parent.find(neighbor) == parent.end()) {
                parent[neighbor] = curr;
                q.push(neighbor);
            }
        }
    }

    if (iterations != nullptr) {
        *iterations = iter;
    }
    return std::vector<PuzzleState>();
}

std::vector<PuzzleState> solveAstar(const PuzzleState& startState, const PuzzleState &desiredState, size_t *iterations) {
    // TODO for Part 2. Returning empty vector for now so it compiles.
    size_t iter = 0;
    using Node = std::pair<int, PuzzleState>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;
    std::map<PuzzleState, int> gScore;
    std::map<PuzzleState, PuzzleState> parent;
    std::set<PuzzleState> closed;

    gScore[startState] = 0;
    parent[startState] = startState;
    pq.push({startState.manhattanDistance(desiredState), startState});

    while (!pq.empty()) {
        PuzzleState curr = pq.top().second;
        pq.pop();

        if (closed.find(curr) != closed.end()) {
            continue;
        }
        closed.insert(curr);
        iter++;

        if (curr == desiredState) {
            if (iterations != nullptr) {
                *iterations = iter;
            }
            std::vector<PuzzleState> path;
            while (curr != startState) {
                path.push_back(curr);
                curr = parent[curr];
            }
            path.push_back(startState);
            std::reverse(path.begin(), path.end());
            return path;
        }

        int tentative_g = gScore[curr] + 1;
        for (const PuzzleState &neighbor : curr.getNeighbors()) {
            if (closed.find(neighbor) != closed.end()) {
                continue;
            }
            if (gScore.find(neighbor) == gScore.end() || tentative_g < gScore[neighbor]) {
                gScore[neighbor] = tentative_g;
                parent[neighbor] = curr;
                int fScore = tentative_g + neighbor.manhattanDistance(desiredState);
                pq.push({fScore, neighbor});
            }
        }
    }

    if (iterations != nullptr) {
        *iterations = iter;
    }
    return std::vector<PuzzleState>();
}