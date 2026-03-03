#include "percolation.h"
#include <stdlib.h>
#include <stdio.h>


// Structure to hold the percolation client data
typedef struct {
    int n;                      // Grid size (n x n)
    int opened_count;           // Count of opened sites
    bool* grid;                 // Flattened 2D array to store open/closed states
    DynamicConnectivity dc;     // DynamicConnectivity structure
    int virtual_top;            // Virtual top site for percolation check
    int virtual_bottom;         // Virtual bottom site for percolation check
} Percolation;

#define INDEX(i, j, n) ((i) * (n) + (j))


Percolation* create_percolation(int n) {
    Percolation* pc = (Percolation*)malloc(sizeof(Percolation));
    if (pc == NULL) return NULL;

    pc->n = n;
    pc->opened_count = 0;

    pc->grid = (bool*)calloc(n * n, sizeof(bool));
    if (pc->grid == NULL) {
        free(pc);
        return NULL;
    }

    pc->virtual_top = n * n;
    pc->virtual_bottom = n * n + 1;

    init_dynamic_connectivity(&pc->dc, n * n + 2);

    return pc;
}


void destroy_percolation(Percolation* pc) {
    if (pc != NULL) {
        if (pc->grid != NULL) {
            free(pc->grid);
        }
        free(pc);
    }
}


int get_opened_count(Percolation* pc) {
    if (pc == NULL) return 0;
    return pc->opened_count;
}


void open_coordinate(Percolation* pc, int i, int j) {
    if (pc == NULL) return;
    if (i < 0 || i >= pc->n || j < 0 || j >= pc->n) return;
    int current_idx = INDEX(i, j, pc->n);
    if (pc->grid[current_idx]) return;

    pc->grid[current_idx] = true;
    pc->opened_count++;

    if (i == 0) {
        add_union(&pc->dc, current_idx, pc->virtual_top);
    }
    if (i == pc->n - 1) {
        add_union(&pc->dc, current_idx, pc->virtual_bottom);
    }

    if (i > 0) {
        int up_idx = INDEX(i - 1, j, pc->n);
        if (pc->grid[up_idx]) {
            add_union(&pc->dc, current_idx, up_idx);
        }
    }
    if (i < pc->n - 1) {
        int down_idx = INDEX(i + 1, j, pc->n);
        if (pc->grid[down_idx]) {
            add_union(&pc->dc, current_idx, down_idx);
        }
    }
    if (j > 0) {
        int left_idx = INDEX(i, j - 1, pc->n);
        if (pc->grid[left_idx]) {
            add_union(&pc->dc, current_idx, left_idx);
        }
    }
    if (j < pc->n - 1) {
        int right_idx = INDEX(i, j + 1, pc->n);
        if (pc->grid[right_idx]) {
            add_union(&pc->dc, current_idx, right_idx);
        }
    }
}


bool is_opened(Percolation* pc, int i, int j) {
    if (pc == NULL) return false;
    if (i < 0 || i >= pc->n || j < 0 || j >= pc->n) return false;
    return pc->grid[INDEX(i, j, pc->n)];
}


bool percolates(Percolation* pc) {
    if (pc == NULL) return false;
    return connected(&pc->dc, pc->virtual_top, pc->virtual_bottom);
}