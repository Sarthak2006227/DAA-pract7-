#include <stdio.h>

int found = 0;

void nextValue(int k, int n, int G[n+1][n+1], int x[n+1]) {
    int j;
    while (1) {
        x[k] = (x[k] + 1) % (n + 1);
        if (x[k] == 0)
            return;
        if (G[x[k - 1]][x[k]] != 0) {
            for (j = 1; j < k; j++) {
                if (x[j] == x[k])
                    break;
            }
            if (j == k) {
                if (k < n || (k == n && G[x[n]][x[1]] != 0))
                    return;
            }
        }
    }
}

void hamiltonian(int k, int n, int G[n+1][n+1], int x[n+1]) {
    while (1) {
        nextValue(k, n, G, x);
        if (x[k] == 0)
            return;
        if (k == n) {
            found = 1;
            for (int i = 1; i <= n; i++)
                printf("%c ", 'A' + x[i] - 1);
            printf("%c\n", 'A' + x[1] - 1);
        } else {
            hamiltonian(k + 1, n, G, x);
        }
    }
}

void displayGraph(int n, int G[n+1][n+1]) {
    printf("Adjacency Matrix:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            printf("%d ", G[i][j]);
        printf("\n");
    }
}

int main() {
    int n = 5;
    int G[6][6] = {
        {0},
        {0, 0, 1, 1, 0, 1}, 
        {0, 1, 0, 1, 1, 0},
        {0, 1, 1, 0, 1, 0}, 
        {0, 0, 1, 1, 0, 1}, 
        {0, 1, 0, 0, 1, 0} 
    };
    int x[6] = {0};

    displayGraph(n, G);
    x[1] = 1; 
    printf("Hamiltonian Cycles:\n");
    hamiltonian(2, n, G, x);

    if (!found)
        printf("No Hamiltonian Cycle found for the given city layout.\n");

    return 0;
}
