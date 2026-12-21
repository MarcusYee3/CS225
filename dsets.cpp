/* Your code here! */
#include "dsets.h"

DisjointSets::DisjointSets(int num) {
    addElements(num);
}

void DisjointSets::addElements(int num) {
    nodes_.resize(nodes_.size() + num, -1);
}

int DisjointSets::find(int elem) {
    if (nodes_[elem] < 0) {
        return elem;
    }
    return nodes_[elem] = find(nodes_[elem]);
}

void DisjointSets::setUnion(int a, int b) {
    int root_a = find(a);
    int root_b = find(b);

    if (root_a == root_b) {
        return;
    }

    int new_size = nodes_[root_a] + nodes_[root_b];

    if (nodes_[root_a] <= nodes_[root_b]) {
        nodes_[root_b] = root_a;
        nodes_[root_a] = new_size;
    } else {
        nodes_[root_a] = root_b;
        nodes_[root_b] = new_size;
    }
}

int DisjointSets::size(int elem) {
    int root = find(elem);
    return -nodes_[root];
}

int DisjointSets::getValue(int elem) const {
    return nodes_[elem];
}