
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 正确定义：INF为足够大的正数，避免溢出
#define MAX_CITY 20
#define INF 999999

// 城市编号（严格对应顺序，不能错）
typedef enum {
    Arad, Zerind, Oradea, Sibiu, Timisoara,
    Lugoj, Mehadia, Drobeta, Craiova, Rimnicu_Vilcea,
    Fagaras, Pitesti, Bucharest, Giurgiu, Urziceni,
    Hirsova, Eforie, Vaslui, Iasi, Neamt
} City;

// 城市名（严格对应enum顺序，不能错）
char* cityNames[] = {
    "Arad", "Zerind", "Oradea", "Sibiu", "Timisoara",
    "Lugoj", "Mehadia", "Drobeta", "Craiova", "Rimnicu Vilcea",
    "Fagaras", "Pitesti", "Bucharest", "Giurgiu", "Urziceni",
    "Hirsova", "Eforie", "Vaslui", "Iasi", "Neamt"
};

// 启发函数 h(n)：到Bucharest的直线距离（严格对应enum顺序，不能错）
int heuristic[MAX_CITY] = {
    366, 374, 380, 253, 329,
    244, 241, 242, 160, 193,
    178,  98,   0,  77,  80,
    151, 161, 199, 226, 234
};

// 邻接矩阵：存储城市间实际距离
int graph[MAX_CITY][MAX_CITY];

// 优先队列节点：f = g + h
typedef struct {
    int f;
    int g;
    int city;
    int path[MAX_CITY];
    int len;
} Node;

// 优先队列（最小堆实现）
Node heap[1000];
int heapSize = 0;

// 堆插入操作
void push(Node n) {
    heap[heapSize++] = n;
    int i = heapSize - 1;
    while (i > 0 && heap[(i-1)/2].f > heap[i].f) {
        Node t = heap[(i-1)/2];
        heap[(i-1)/2] = heap[i];
        heap[i] = t;
        i = (i-1)/2;
    }
}

// 堆弹出操作
Node pop() {
    Node minNode = heap[0];
    heap[0] = heap[--heapSize];
    int i = 0;
    while (1) {
        int left = 2*i+1;
        int right = 2*i+2;
        int minIdx = i;
        if (left < heapSize && heap[left].f < heap[minIdx].f)
            minIdx = left;
        if (right < heapSize && heap[right].f < heap[minIdx].f)
            minIdx = right;
        if (minIdx == i) break;
        Node t = heap[i];
        heap[i] = heap[minIdx];
        heap[minIdx] = t;
        i = minIdx;
    }
    return minNode;
}

// 初始化地图：严格按照罗马尼亚地图设置边
void initGraph() {
    // 1. 先把所有边初始化为INF（无穷大，代表不连通）
    for (int i = 0; i < MAX_CITY; i++) {
        for (int j = 0; j < MAX_CITY; j++) {
            graph[i][j] = INF;
        }
    }

    // 2. 手动设置所有连通的边（双向）
    graph[Arad][Zerind] = 75;    graph[Zerind][Arad] = 75;
    graph[Arad][Sibiu] = 140;    graph[Sibiu][Arad] = 140;
    graph[Arad][Timisoara] = 118; graph[Timisoara][Arad] = 118;

    graph[Zerind][Oradea] = 71;  graph[Oradea][Zerind] = 71;
    graph[Oradea][Sibiu] = 151;  graph[Sibiu][Oradea] = 151;

    graph[Sibiu][Fagaras] = 99;  graph[Fagaras][Sibiu] = 99;
    graph[Sibiu][Rimnicu_Vilcea] = 80; graph[Rimnicu_Vilcea][Sibiu] = 80;

    graph[Timisoara][Lugoj] = 111; graph[Lugoj][Timisoara] = 111;
    graph[Lugoj][Mehadia] = 70;    graph[Mehadia][Lugoj] = 70;
    graph[Mehadia][Drobeta] = 75;  graph[Drobeta][Mehadia] = 75;
    graph[Drobeta][Craiova] = 120; graph[Craiova][Drobeta] = 120;

    graph[Craiova][Rimnicu_Vilcea] = 146; graph[Rimnicu_Vilcea][Craiova] = 146;
    graph[Craiova][Pitesti] = 138; graph[Pitesti][Craiova] = 138;

    graph[Rimnicu_Vilcea][Pitesti] = 97; graph[Pitesti][Rimnicu_Vilcea] = 97;
    graph[Fagaras][Bucharest] = 211;     graph[Bucharest][Fagaras] = 211;
    graph[Pitesti][Bucharest] = 101;     graph[Bucharest][Pitesti] = 101;

    graph[Bucharest][Giurgiu] = 90; graph[Giurgiu][Bucharest] = 90;
    graph[Bucharest][Urziceni] = 85; graph[Urziceni][Bucharest] = 85;

    graph[Urziceni][Vaslui] = 142; graph[Vaslui][Urziceni] = 142;
    graph[Urziceni][Hirsova] = 98; graph[Hirsova][Urziceni] = 98;
    graph[Hirsova][Eforie] = 86;   graph[Eforie][Hirsova] = 86;
    graph[Vaslui][Iasi] = 92;      graph[Iasi][Vaslui] = 92;
    graph[Iasi][Neamt] = 87;       graph[Neamt][Iasi] = 87;
}

// A*算法主函数
void aStar(int start, int end) {
    heapSize = 0;

    // 初始化起点节点
    Node startNode;
    startNode.g = 0;
    startNode.f = heuristic[start];
    startNode.city = start;
    startNode.path[0] = start;
    startNode.len = 1;
    push(startNode);

    // 记录已访问节点的最小g值
    int visited[MAX_CITY];
    memset(visited, 0, sizeof(visited));

    while (heapSize > 0) {
        Node cur = pop();

        // 到达终点，输出结果
        if (cur.city == end) {
            printf("最短路径：");
            for (int i = 0; i < cur.len; i++) {
                if (i > 0) printf(" → ");
                printf("%s", cityNames[cur.path[i]]);
            }
            printf("\n总距离：%d\n", cur.g);
            return;
        }

        // 已访问过的节点跳过
        if (visited[cur.city]) continue;
        visited[cur.city] = 1;

        // 遍历所有邻居
        for (int i = 0; i < MAX_CITY; i++) {
            if (graph[cur.city][i] != INF && !visited[i]) {
                Node next;
                next.g = cur.g + graph[cur.city][i];
                next.f = next.g + heuristic[i];
                next.city = i;
                memcpy(next.path, cur.path, sizeof(cur.path));
                next.path[cur.len] = i;
                next.len = cur.len + 1;
                push(next);
            }
        }
    }
    printf("未找到可行路径！\n");
}

int main() {
    initGraph();
    aStar(Arad, Bucharest);
    system("pause");
    return 0;
}