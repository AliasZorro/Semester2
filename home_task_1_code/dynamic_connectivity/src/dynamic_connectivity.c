#include "dynamic_connectivity.h"

int id[N]; 
int sz[N]; 


void initialize_weighted_quick_union() {
    for (int i = 0; i < N; i++) id[i] = i;
    for (int i = 0; i < N; i++) sz[i] = 1; 
}

int root_quick_union(const int* id, int i) {
    while (i != id[i]) {
    i = id[i];
    }
    return i;
}

bool is_connected_quick_union(const int* id, int p, int q) {
    return root_quick_union(id, p) == root_quick_union(id, q);
}

void union_weighted_quick_union(int* id, int p, int q) {
    int root_p = root_quick_union(id, p);
    int root_q = root_quick_union(id, q);
    if (root_p == root_q) return ;
    if (sz[root_p] < sz[root_q]) {
        id[root_p] = root_q;
        sz[root_q] += sz[root_p];
    } else {
        id[root_q] = root_p;
        sz[root_p] += sz[root_q];
    }
}
