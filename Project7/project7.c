#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 10
#define E 20
#define INF 1000000000

void line() { for (int i = 0; i < 60; i++) putchar('-'); putchar('\n'); }

int main() {
    int adj[V][V], dist[V][V], nxt[V][V];
    int i, j, k;

    for (i = 0; i < V; i++) for (j = 0; j < V; j++) { adj[i][j] = 0; dist[i][j] = INF; nxt[i][j] = -1; }
    for (i = 0; i < V; i++) { dist[i][i] = 0; nxt[i][i] = i; }

    srand((unsigned)time(NULL));
    int added = 0;
    while (added < E) {
        int a = rand() % V;
        int b = rand() % V;
        if (a == b || adj[a][b]) continue;
        int w = rand() % 10 + 1;
        adj[a][b] = adj[b][a] = w;
        dist[a][b] = dist[b][a] = w;
        nxt[a][b] = b; nxt[b][a] = a;
        added++;
    }

    printf("\n[ 그래프 생성 결과 ]\n");
    printf("정점 수: %d, 간선 수: %d\n", V, E);
    line();
    printf("간선 목록 (정점1 정점2 가중치)\n");
    line();
    for (i = 0; i < V; i++) for (j = i + 1; j < V; j++) if (adj[i][j]) printf("%2d -- %2d   (가중치: %2d)\n", i + 1, j + 1, adj[i][j]);

    for (k = 0; k < V; k++)
        for (i = 0; i < V; i++)
            for (j = 0; j < V; j++)
                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    nxt[i][j] = nxt[i][k];
                }

    line();
    printf("모든 정점 쌍 최단 경로 (총 45쌍)\n");
    line();
    printf("출발  도착   거리      경로\n");
    line();

    for (i = 0; i < V; i++) for (j = i + 1; j < V; j++) {
        if (dist[i][j] == INF) {
            printf("%3d → %3d   도달 불가\n", i + 1, j + 1);
            continue;
        }
        printf("%3d → %3d   %4d      ", i + 1, j + 1, dist[i][j]);
        int u = i;
        printf("%d", u + 1);
        while (u != j) { u = nxt[u][j]; printf(" → %d", u + 1); }
        printf("\n");
    }

    line();
    return 0;
}
