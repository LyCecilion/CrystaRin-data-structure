# 图

一棵树用唯一的双亲描述层级，但课程可能同时要求两门先修课，城市之间也可能有多条路线可以到达同一目的地。我们需要一种不要求唯一前驱、也不预先排除环的结构。本章用**图**表示这类关系：先解决如何存储、如何访问，再分别讨论如何以最低成本连通所有顶点、如何寻找最短路线，以及如何安排有依赖的活动。

## 考点速查

本节供复习与自测。初读时可以先跳过，结论的前提和推导都在正文。

| 问题 | 首先检查什么 |
| --- | --- |
| 根据度数求边数 | 无向图度数和等于 $2m$；有向图入度和、出度和各等于 $m$ |
| 按顶点查边或枚举邻接点 | 邻接矩阵判定某条边为常数时间；邻接表枚举只扫描实际存在的记录 |
| 手算 DFS / BFS | 固定起点、邻接点次序和换根规则；BFS 在入队时标记 |
| 构造最小生成树 | 无向带权连通图；Prim 比较跨割边，Kruskal 比较连接不同分量的边 |
| 求最短路 | BFS 求等单位代价的最少边数；Dijkstra 要求边权非负；Floyd 的中转点循环在最外层 |
| 判定能否拓扑排序 | 有向图必须无环；删零入度点时，若尚有顶点却无可选点，则有环 |
| 求工程工期和关键活动 | AOE 网络按拓扑序从前向后取最大值，再逆序取最小值；活动时差为零才是关键活动 |

## 图的基本概念

### 顶点、边与方向

航线若只允许单向飞行，就不能把「从 $A$ 到 $B$」和「从 $B$ 到 $A$」合并成一项；若两座城市之间的道路可以双向通行，用一条无向边即可表达这种对称关系。

**图**记为 $G=(V,E)$，其中 $V$ 是有限非空的**顶点集**，$E$ 是**边集**。记 $n=|V|$、$m=|E|$。本章讨论**简单图**：排除连接自身的**自环**，也排除端点相同的**重边**（有向图只排除同向重边，反向两条弧可以同时存在）。

![同一组顶点上的有向图与无向图](images/graph-types.svg)

图中的箭头由**弧尾**指向**弧头**；无箭头的线同时连接两个端点。无向图中的一条边不是两条弧，只是可以从任一端沿它到达另一端。

| 易混淆点 | 无向图 | 有向图 |
| --- | --- | --- |
| 边的表示 | 无序对 $\{u,v\}$ | 有序对 $(u,v)$，又称**弧** |
| 邻接 | $u$ 与 $v$ 互为**邻接点** | $(u,v)$ 使 $v$ 成为 $u$ 的出邻接点、$u$ 成为 $v$ 的入邻接点 |
| 顶点的度 | **度** $\deg(v)$ 为关联边数 | **入度** $\deg^-(v)$ 数以 $v$ 为弧头的弧，**出度** $\deg^+(v)$ 数以 $v$ 为弧尾的弧；总度为两者之和 |
| 简单图最多边数 | $n(n-1)/2$ | $n(n-1)$ |

**邻接**说的是两个顶点的关系；**关联**说的是边与端点的关系。以弧 $0\to1,\ 0\to2,\ 2\to1,\ 1\to0$ 为例，顶点 $0$ 的出度为 $2$、入度为 $1$；顶点 $1$ 的出度为 $1$、入度为 $2$。每条弧恰贡献一次入度、一次出度，所以

$$
\sum_{v\in V}\deg^-(v)=\sum_{v\in V}\deg^+(v)=m.
$$

无向边在每个端点各计一次，故 $\sum_v\deg(v)=2m$；有向图的总度和也等于 $2m$。

没有关联边的顶点称为**孤立顶点**。达到边数上限的简单图称为**完全图**；有向完全图的任意两个不同顶点之间有两条方向相反的弧。

本章实现将顶点编号为 $0,\ldots,n-1$；图中也可能标成 $1,\ldots,n$，例如后面的工程调整思考题。这只是标法不同。

### 路径、回路与带权图

能从 $0$ 走到 $3$ 并不要求两者直接相邻：例如在含边 $\{0,1\},\{1,3\},\{3,2\},\{2,0\}$ 的无向图中，可以依次经过 $0,1,3$。本章沿用课程的宽义说法：相邻两项之间都有一条可沿行进方向经过的边，这样的顶点序列称为**路径**；所有顶点互不重复的路径称为**简单路径**。只含一个顶点的序列是长度为零的路径。

首尾相同的路径称为**回路**。至少经过一条边、除首尾外顶点互异且不重复使用边的回路称为**简单环**（简单回路）。下面仍以这张无向图为例，对比简单路径、一般回路和简单环。

| 易混淆点 | 例子 | 判别依据 |
| --- | --- | --- |
| 简单路径 | $0,1,3,2$ | 顶点不重复 |
| 回路，但不是简单环 | $0,1,0$ | 首尾相同，边有重复 |
| 简单环 | $0,1,3,2,0$ | 首尾相同，边无重复，也没有其他重复顶点 |

在无向图中，$0,1,0$ 虽然回到了起点，但来回走的是同一条边 $\{0,1\}$，所以不是简单环。简单无向图没有自环，也没有连接同一对顶点的第二条边，因此简单环至少有三条边。简单有向图则不同：$0\to1$ 与 $1\to0$ 是两条不同的弧，可以构成一个有向二环。

无权图的**路径长度**按边数计，例如 $0,1,3$ 的长度为 $2$。若每条边附有一个量值，则称为**带权图**（课件也称**网络**），该量值称为**权**；相同路径的长度改为沿途边权之和。若两条边的权分别为 $4$、$7$，长度就是 $11$。权能否为零或负数由问题和算法决定，并非图的定义所限。

### 子图、连通与强连通

从原图中保留部分顶点和部分边，只要保留下来的每条边的两个端点都仍在图中，就得到一个**子图**。指定顶点集合后，若把原图在这组顶点内部的边全部保留，则得到它们的**诱导子图**。例如在上述四边形中，保留顶点 $\{0,1,2\}$ 时，诱导子图必须同时保留 $\{0,1\}$ 和 $\{0,2\}$；只保留其中一条仍是子图，但不是诱导子图。

| 易混淆点 | 对顶点的要求 | 对整组顶点的要求 |
| --- | --- | --- |
| 无向**连通** | 两点之间存在路径 | 图中任意两点连通，则图为**连通图**；不能再扩大的连通子图叫**连通分量** |
| 有向**可达** | 沿箭头从 $u$ 能到 $v$，反向未必成立 | 若任意两点都互相可达，则图**强连通**；不能再扩大的强连通子图叫**强连通分量** |

例如无向边 $0-1,1-2$ 加上孤立顶点 $3$，有两个连通分量：$\{0,1,2\}$ 和 $\{3\}$。这里的「极大」是指在原图中不能再扩张，不是说分量一定拥有最多顶点。连通的非空无向图也有连通分量，恰为自身。

有向图的强连通分量在后面拓扑排序一节的选读里还会用到。

## 图的存储

### 邻接矩阵与邻接表

同样有 $100$ 个顶点，无向图可以只有 $100$ 条边，也可以有 $4\,000$ 条边。边数与顶点数同量级的图通常称为**稀疏图**；边数接近 $n^2$ 量级的图通常称为**稠密图**。这两个术语描述边数相对于顶点数的规模，没有通用的分界线。邻接矩阵为每对顶点预留格子，在稠密图中较少浪费；邻接表只记录实际存在的边，更适合稀疏图。

如果经常问「$u$ 到 $v$ 有没有一条直接的边」，可以为每对顶点预留一个格子。如果经常问「从 $u$ 出发能直接去哪些顶点」，则只记录实际存在的邻接点，可以避免逐格检查不存在的边。

- **邻接矩阵**：第 $u$ 行、第 $v$ 列的格子记录从 $u$ 到 $v$ 是否有边，有边时还能记录边权。无向图的矩阵对称；有向图沿第 $u$ 行查 $u$ 的出边，沿第 $u$ 列查 $u$ 的入边。
- **无权与带权的记法**：无权图只区分有边和无边，可以用 $1$ 表示有边、$0$ 表示无边。带权图中的 $0$ 可以是实际边权，不能同时表示无边。零权边在最短路径一节会用到。
- **本章的无边标记**：存储矩阵用 $\infty$（`GRAPH_INF`）表示无边。矩阵对角线对应从顶点到自身的边；简单图没有自环，因此这些格子也记为 $\infty$。
- **邻接表**：顶点表按编号索引，每个顶点的表头指向一条邻接链。普通有向邻接表存**出边表**，每条弧一个记录；若按弧头组织，则称**逆邻接表**（入边表）。普通无向邻接表每条边有两个记录，分别挂到两个端点的链上。

![同一无向图的邻接矩阵和邻接表](images/graph-storage.svg)

图中的顶点 $3$ 有三个邻接点。在矩阵中，沿第 $3$ 行找到对应的三个有效格；在邻接表中，从第 $3$ 个表头出发只经过这三个记录。顶点 $5$ 则没有任何记录，其矩阵行也没有有效格。固定顶点编号后，邻接矩阵的内容确定；邻接表中的记录可按不同顺序链接，逻辑上仍是同一张图。

图的常见操作还包括按顶点值定位编号、增删边和删除顶点。

### 接口约定

| 主题 | 约定 |
| --- | --- |
| 输入数组与所有权 | 调用者提供目标对象和含 `edge_count` 项的输入数组，两者不重叠；零条边时输入数组可传 `NULL`。目标对象内嵌数组，无须销毁，不保存指向输入数组的指针。 |
| 顶点编号与权值类型 | `GraphEdge` 的 `from`、`to` 都是从 $0$ 起的顶点编号。无权输入把每条边的 `weight` 赋为 `1`。示例要求 `int` 的取值范围不超过 32 位有符号整数；路径长度、总权和工期等累计量使用 `int64_t`。 |
| 顶点数与零顶点输入 | 四种建图函数都接受 $0\le n\le$ `GRAPH_CAPACITY`。实现额外接受零顶点输入，便于构造和遍历；涉及连通性、生成树等结论时，仍按非空图讨论。 |
| 重边检查与容量 | 建图前用一个 64 位掩码记录每个顶点已见过的邻接点，以检查重边。因此顶点容量不超过 $64$，本章的 `GRAPH_CAPACITY` 为 $32$。 |
| 拒绝的输入 | 拒绝超出范围的顶点数、为负或超过简单图上限的边数，以及越界端点、自环和重边。无向边只输入一次；交换端点后输入同一条边也算重复。 |
| 失败时目标对象不变 | 建图函数返回 `false` 时，目标对象保持不变。 |
| 内部表示与链顺序 | 只可访问有效编号对应的项和已写入的记录。矩阵用 `GRAPH_INF` 表示缺边；`GraphList` 用 `-1` 表示没有记录或链结束。邻接链按输入顺序排列。 |
| 按顶点值定位编号 | 已知顶点编号，不等于已知顶点携带的值后再查编号。未建索引时，后者需要扫描顶点表；本文从已编号的边序列建图，不负责查找编号。 |
| 删除顶点 | 若支持删除顶点，必须一并处理与该顶点关联的所有边；若还要求剩余顶点连续编号，重新编号也是额外工作。 |

### 代码实现

记录的链接使用数组下标而非堆指针，其作用与单链表的 `next` 相同。记录按输入顺序加入，用临时链尾下标把每次接链的代价限制为常数。先验证完整输入再写目标对象，可以避免重复边导致一半更新成功。

```c
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

enum
{
    GRAPH_CAPACITY = 32,
    GRAPH_ARC_CAPACITY = GRAPH_CAPACITY * (GRAPH_CAPACITY - 1),
    GRAPH_EDGE_CAPACITY = GRAPH_ARC_CAPACITY / 2
};

_Static_assert(INT_MIN >= INT32_MIN && INT_MAX <= INT32_MAX, "edge weights must fit in int32_t");
_Static_assert(GRAPH_CAPACITY <= 64, "vertex numbers must fit in a 64-bit mask");

#define GRAPH_INF INT64_MAX

typedef struct
{
    int from;
    int to;
    int weight;
} GraphEdge;

typedef struct
{
    int vertex_count;
    bool directed;
    int64_t weight[GRAPH_CAPACITY][GRAPH_CAPACITY];
} GraphMatrix;

typedef struct
{
    int to;
    int weight;
    int next;
} GraphArc;

typedef struct
{
    int vertex_count;
    bool directed;
    int first[GRAPH_CAPACITY];
    GraphArc arcs[GRAPH_ARC_CAPACITY];
} GraphList;

static bool graph_edges_valid(int vertex_count, bool directed, const GraphEdge *edges,
                              int edge_count)
{
    if (vertex_count < 0 || vertex_count > GRAPH_CAPACITY || edge_count < 0)
    {
        return false;
    }
    int max_edges = vertex_count * (vertex_count - 1);
    if (edge_count > (directed ? max_edges : max_edges / 2))
    {
        return false;
    }

    uint64_t seen[GRAPH_CAPACITY];
    for (int i = 0; i < vertex_count; ++i)
    {
        seen[i] = 0;
    }
    for (int i = 0; i < edge_count; ++i)
    {
        int from = edges[i].from;
        int to = edges[i].to;
        if (from < 0 || from >= vertex_count || to < 0 || to >= vertex_count || from == to)
        {
            return false;
        }
        uint64_t bit = UINT64_C(1) << to;
        if ((seen[from] & bit) != 0)
        {
            return false;
        }
        seen[from] |= bit;
        if (!directed)
        {
            seen[to] |= UINT64_C(1) << from;
        }
    }
    return true;
}

bool graph_matrix_build(GraphMatrix *graph, int vertex_count, bool directed, const GraphEdge *edges,
                        int edge_count)
{
    if (!graph_edges_valid(vertex_count, directed, edges, edge_count))
    {
        return false;
    }
    graph->vertex_count = vertex_count;
    graph->directed = directed;
    for (int from = 0; from < vertex_count; ++from)
    {
        for (int to = 0; to < vertex_count; ++to)
        {
            graph->weight[from][to] = GRAPH_INF;
        }
    }
    for (int i = 0; i < edge_count; ++i)
    {
        GraphEdge edge = edges[i];
        graph->weight[edge.from][edge.to] = edge.weight;
        if (!directed)
        {
            graph->weight[edge.to][edge.from] = edge.weight;
        }
    }
    return true;
}

static void graph_list_append(GraphList *graph, int *tail, int index, int from, int to, int weight)
{
    graph->arcs[index] = (GraphArc){.to = to, .weight = weight, .next = -1};
    if (tail[from] == -1)
    {
        graph->first[from] = index;
    }
    else
    {
        graph->arcs[tail[from]].next = index;
    }
    tail[from] = index;
}

bool graph_list_build(GraphList *graph, int vertex_count, bool directed, const GraphEdge *edges,
                      int edge_count)
{
    if (!graph_edges_valid(vertex_count, directed, edges, edge_count))
    {
        return false;
    }
    graph->vertex_count = vertex_count;
    graph->directed = directed;
    int tail[GRAPH_CAPACITY];
    for (int i = 0; i < vertex_count; ++i)
    {
        graph->first[i] = -1;
        tail[i] = -1;
    }
    int index = 0;
    for (int i = 0; i < edge_count; ++i)
    {
        GraphEdge edge = edges[i];
        graph_list_append(graph, tail, index++, edge.from, edge.to, edge.weight);
        if (!directed)
        {
            graph_list_append(graph, tail, index++, edge.to, edge.from, edge.weight);
        }
    }
    return true;
}
```

### 复杂度分析

下表按有效区域计；在邻接表中，$d^+(u)$ 表示有向图的出度，在无向图中用 $\deg(u)$ 代替。

| 操作 | 邻接矩阵 | 普通邻接表（出边表） |
| --- | --- | --- |
| 从编号边集建图 | $\Theta(n^2+m)$ | $\Theta(n+m)$ |
| 存储有效区域 | $\Theta(n^2)$ | $\Theta(n+m)$ |
| 检查 $u\to v$ 是否存在 | $\Theta(1)$ | 最坏 $\Theta(1+d^+(u))$ |
| 枚举 $u$ 的出邻接点 | $\Theta(n)$ | $\Theta(1+d^+(u))$ |
| 有向图枚举 $u$ 的入邻接点 | $\Theta(n)$ | 无入边索引时最坏 $\Theta(n+m)$ |

这里的代码为容量预留整块数组：若容量为 $C$，两种结构实际都预留 $\Theta(C^2)$；邻接表只写有效记录，若改为按实际顶点和边数提供存储，其空间才随 $n+m$ 增长。给定邻接表前驱时摘链为常数时间，但按端点删除仍要先定位记录；无向普通邻接表还要处理另一端的对应记录。

### 十字链表与邻接多重表

普通有向出边表对顺向访问友好，却不能直接沿入弧找前驱。若同时维护两份边权记录，每次改权还要同步两份。**十字链表**把一条弧的记录同时挂到两条链里：一条属于弧尾的出边链，另一条属于弧头的入边链。

![有向图的十字链表](images/graph-crosslist.svg)

先区分两类编号：`tail` 和 `head` 存的是**顶点编号**；表头和后继链接存的是**弧记录下标**。实线沿出边链，虚线沿入边链。不论箭头落在目标记录的哪一格，都指向**整条弧记录**；`-1` 表示表头为空或链已结束。图中省略了代码中的边权 `edge.weight`。

| 图中字段 | 代码中的字段 | 含义 |
| --- | --- | --- |
| `tail` | `arcs[i].edge.from` | 弧尾：这条弧从哪个顶点出发 |
| `head` | `arcs[i].edge.to` | 弧头：这条弧指向哪个顶点；不是链表表头 |
| `firstout` | `first_out[v]` | 顶点 `v` 的第一条出弧 |
| `firstin` | `first_in[v]` | 顶点 `v` 的第一条入弧 |
| `tlink` | `arcs[i].next_out` | 下一条同弧尾（`tail`）的弧 |
| `hlink` | `arcs[i].next_in` | 下一条同弧头（`head`）的弧 |

用同一条弧 $a_0=(0,1)$ 走两遍：

- **枚举顶点 $0$ 的出边**：从 `first_out[0]` 找到 $a_0$，再沿它的 `tlink` 找到 $a_1=(0,2)$。两条弧都从 $0$ 出发。
- **枚举顶点 $1$ 的入边**：从 `first_in[1]` 也找到 $a_0$，这次沿它的 `hlink` 找到 $a_2=(2,1)$。两条弧都指向 $1$。

两个表头引用的是**同一条** $a_0$。按图中 $a_0$ 到 $a_3$ 的顺序传入弧，代码会倒序头插。轮到 $a_0$ 时，两个旧表头分别是 $a_1$ 和 $a_2$；先把它们存进 $a_0$ 的两个链接，再让两个表头都指向 $a_0$。

普通无向邻接表则把一条边复制成两个记录。**邻接多重表**用一个记录保存两个端点，并把它同时挂到两端的边链。与十字链表不同，没有固定的「入」和「出」：从某顶点进入一条边记录，必须看当前顶点是它的哪个端点，才能选择相应链接。

![无向图的邻接多重表](images/graph-multilist.svg)

这里也要区分顶点编号和边记录下标。`ivex`、`jvex` 存的是两个端点，谁在前只是记录的写法，**不表示边有方向**。其余三个字段存边记录下标，`-1` 的含义与上图相同，箭头也指向整条记录。

| 图中字段 | 代码中的字段 | 含义 |
| --- | --- | --- |
| `ivex` | `edges[i].edge.from` | 这条边记录的第一个端点 |
| `jvex` | `edges[i].edge.to` | 这条边记录的第二个端点 |
| `firstedge` | `first[v]` | 顶点 `v` 的第一条关联边 |
| `ilink` | `edges[i].next_from` | 在第一个端点的链上，排在这条边之后的边 |
| `jlink` | `edges[i].next_to` | 在第二个端点的链上，排在这条边之后的边 |

例如 $e_0=\{0,1\}$ 同时是顶点 $0$ 和 $1$ 的第一条关联边。枚举顶点 $0$ 时，$0$ 是 $e_0$ 的 `ivex`，所以沿 `ilink` 找到 $e_1=\{0,2\}$。枚举顶点 $1$ 时，$1$ 是 $e_0$ 的 `jvex`，所以沿 `jlink` 找到 $e_2=\{1,2\}$。

注意，**走完整条链时，固定的是要查的顶点，不是要跟的字段**。继续枚举顶点 $1$，到达 $e_2$ 后，$1$ 变成了这条记录的 `ivex`，下一步要改跟 `ilink`，才能找到 $e_3=\{1,3\}$。这就是 `graph_multi_next` 每次都要比较 `vertex` 和当前记录的 `edge.from` 的原因。

| 易混淆点 | 十字链表 | 邻接多重表 |
| --- | --- | --- |
| 适用逻辑结构 | 有向图 | 无向图 |
| 顶点的表头 | 入边、出边各一个 | 关联边表头一个 |
| 同一记录属于 | 弧尾的出边链、弧头的入边链 | 两个端点各自的关联边链 |
| 下一项怎么选 | 取决于查的是入边还是出边 | 取决于当前顶点匹配哪个端点 |

#### 接口约定

`graph_cross_build` 构造有向图的十字链表，`graph_multi_build` 构造无向图的邻接多重表；继承前述建图约定。记录下标等于该边在输入数组中的下标。`graph_multi_next` 的 `index` 必须是与 `vertex` 关联的有效边下标，返回下一条关联边的下标，无下一条返回 `-1`。

#### 代码实现

两种构造均从最后一条输入边向前处理，每次在两条链中头插。这样不必另存链尾，也能让遍历各条链时看到的记录按输入顺序排列。

```c
typedef struct
{
    GraphEdge edge;
    int next_out;
    int next_in;
} GraphCrossArc;

typedef struct
{
    int vertex_count;
    int first_out[GRAPH_CAPACITY];
    int first_in[GRAPH_CAPACITY];
    GraphCrossArc arcs[GRAPH_ARC_CAPACITY];
} GraphCrossList;

typedef struct
{
    GraphEdge edge;
    int next_from;
    int next_to;
} GraphMultiEdge;

typedef struct
{
    int vertex_count;
    int first[GRAPH_CAPACITY];
    GraphMultiEdge edges[GRAPH_EDGE_CAPACITY];
} GraphMultiList;

bool graph_cross_build(GraphCrossList *graph, int vertex_count, const GraphEdge *edges,
                       int edge_count)
{
    if (!graph_edges_valid(vertex_count, true, edges, edge_count))
    {
        return false;
    }
    graph->vertex_count = vertex_count;
    for (int i = 0; i < vertex_count; ++i)
    {
        graph->first_out[i] = -1;
        graph->first_in[i] = -1;
    }
    for (int i = edge_count - 1; i >= 0; --i)
    {
        GraphEdge edge = edges[i];
        graph->arcs[i] = (GraphCrossArc){
            .edge = edge,
            .next_out = graph->first_out[edge.from],
            .next_in = graph->first_in[edge.to],
        };
        graph->first_out[edge.from] = i;
        graph->first_in[edge.to] = i;
    }
    return true;
}

bool graph_multi_build(GraphMultiList *graph, int vertex_count, const GraphEdge *edges,
                       int edge_count)
{
    if (!graph_edges_valid(vertex_count, false, edges, edge_count))
    {
        return false;
    }
    graph->vertex_count = vertex_count;
    for (int i = 0; i < vertex_count; ++i)
    {
        graph->first[i] = -1;
    }
    for (int i = edge_count - 1; i >= 0; --i)
    {
        GraphEdge edge = edges[i];
        graph->edges[i] = (GraphMultiEdge){
            .edge = edge,
            .next_from = graph->first[edge.from],
            .next_to = graph->first[edge.to],
        };
        graph->first[edge.from] = i;
        graph->first[edge.to] = i;
    }
    return true;
}

int graph_multi_next(const GraphMultiList *graph, int vertex, int index)
{
    const GraphMultiEdge *edge = &graph->edges[index];
    return vertex == edge->edge.from ? edge->next_from : edge->next_to;
}
```

#### 复杂度分析

两种构造均为 $\Theta(n+m)$ 时间，逻辑存储均为 $\Theta(n+m)$，代码按固定容量预留空间。十字链表可按入度或出度枚举对应弧，邻接多重表可按度数枚举关联边。共享记录省去了同步更新两份边权，但删除边依然需要从两条链中摘除；只有两边的前驱链接都已定位时，改链才是常数时间。

## 图的遍历

### 算法思想

树的遍历沿孩子指针向下，不会重新进入祖先。图却可以从 $0$ 走到 $1$，沿同一条无向边立即回到 $0$，也可能绕一圈从另一条边回来。为避免重复访问，每次**首次发现**顶点时就做标记，以后遇到它便跳过。

**扩展**一个顶点，就是检查它的邻接点，看看还能发现哪些新顶点。**深度优先搜索**（DFS）一发现新的邻接点就递归进入，直到当前分支无法再深入，才返回上层继续检查。

**广度优先搜索**（BFS）则把刚发现的顶点放入队列，按先入先出的顺序逐个扩展。二者的区别不在于用哪种存储结构，而在于什么时候扩展顶点。

![同一张图的 DFS 与 BFS 发现边](images/graph-traversal.svg)

图中高亮的是**发现边**，即第一次发现新顶点时所走的边，而不是搜索检查过的所有边。

以 $0$ 为起点，按编号升序枚举邻接点，DFS 依次走到 $1,3,2$。此时 $2$ 的邻接点 $0,3$ 都已发现，于是回到 $3$ 才进入 $4$。这一轮的发现顺序是 $0,1,3,2,4$，随后从未发现的 $5$ 另起一轮。

BFS 的变化如下。处理 $2$ 时虽然还有一条边到 $3$，但 $3$ 在处理 $1$ 时已经入队；若延至出队才标记，这里会把 $3$ 重复排入队列。

| 本轮扩展 | 扩展后等待队列 | 当前发现序列 |
| --- | --- | --- |
| 尚未扩展，先发现 $0$ | $0$ | $0$ |
| $0$ | $1,2$ | $0,1,2$ |
| $1$ | $2,3$ | $0,1,2,3$ |
| $2$ | $3$ | $0,1,2,3$ |
| $3$ | $4$ | $0,1,2,3,4$ |
| $4$ | 空 | $0,1,2,3,4$ |
| 从 $5$ 开始并扩展它 | 空 | $0,1,2,3,4,5$ |

| 易混淆点 | DFS | BFS |
| --- | --- | --- |
| 接下来扩展谁 | 刚发现的邻接点 | 等待最久的顶点 |
| 保存的待办状态 | 当前搜索路径及各层扫描进度 | 已发现、尚待扩展的顶点 |
| 发现边能保证什么 | 构成搜索树，不保证到根的边数最少 | 从本轮起点沿发现边到顶点，所走边数最少 |

BFS 按边数分层：依次扩展第 $k$ 层的顶点时，新发现的顶点进入第 $k+1$ 层，排在队列中余下的第 $k$ 层顶点之后。

如果从本轮起点到某点还有一条边数更少的路径，那么那条路径上的前驱本该在更早一层扩展。到那时就会发现该点，不会等到这一层才发现。这一结论只针对从**本轮起点**出发的边数；带权路线不能仅凭边数比较代价。

单次搜索只覆盖从起点可达的顶点。要遍历全图，就按顶点编号找未发现的顶点作为新起点。无向图中每一轮恰处理一个连通分量；有向图中一轮不等于一个强连通分量。

搜索序列并无天然唯一性；固定起点顺序、邻接点顺序和算法后，序列才确定。

### 接口约定

`graph_matrix_dfs`、`graph_matrix_bfs`、`graph_list_dfs`、`graph_list_bfs` 输入有效图和调用者提供的 `GraphWalk` 输出对象，不修改图，也不读边权。它们按编号递增选择根：非空图先从 `0` 出发，再补扫。矩阵按列号、邻接表按链顺序枚举出边。

`order[0..length)` 保存顶点的发现顺序；`parent[v]` 是首次发现 `v` 的顶点，若 `v` 是本轮根则为 `-1`。空图只产生 `length == 0`，未要求初始化有效范围之外的数组项。

### 代码实现

先看邻接矩阵版。`parent[v]` 既记录发现 `v` 的顶点，也充当发现标记：`-2` 表示未发现，`-1` 表示已发现且是本轮的根，非负值则是发现它的顶点编号。因此不必另设标记数组。

BFS 的发现顺序就是入队顺序，可以直接把 `order` 中尚未扩展的后缀当作队列。`front` 指向下一项待扩展的顶点，`length` 标记队尾之后的位置；发现新顶点时把它追加到结果，也就完成了入队。已经扩展的顶点仍留在数组中，作为发现顺序的一部分。

一轮搜索结束后，外层循环继续按编号递增检查顶点，跳过已经发现的点；遇到的第一个未发现顶点就是下一轮的根。

```c
enum
{
    GRAPH_UNDISCOVERED = -2
};

typedef struct
{
    int length;
    int order[GRAPH_CAPACITY];
    int parent[GRAPH_CAPACITY];
} GraphWalk;

static void graph_walk_init(GraphWalk *walk, int vertex_count)
{
    walk->length = 0;
    for (int i = 0; i < vertex_count; ++i)
    {
        walk->parent[i] = GRAPH_UNDISCOVERED;
    }
}

static void graph_discover(GraphWalk *walk, int vertex, int parent)
{
    walk->parent[vertex] = parent;
    walk->order[walk->length++] = vertex;
}

static void graph_matrix_dfs_visit(const GraphMatrix *graph, int from, GraphWalk *walk)
{
    for (int to = 0; to < graph->vertex_count; ++to)
    {
        if (graph->weight[from][to] != GRAPH_INF && walk->parent[to] == GRAPH_UNDISCOVERED)
        {
            graph_discover(walk, to, from);
            graph_matrix_dfs_visit(graph, to, walk);
        }
    }
}

void graph_matrix_dfs(const GraphMatrix *graph, GraphWalk *walk)
{
    graph_walk_init(walk, graph->vertex_count);
    for (int root = 0; root < graph->vertex_count; ++root)
    {
        if (walk->parent[root] == GRAPH_UNDISCOVERED)
        {
            graph_discover(walk, root, -1);
            graph_matrix_dfs_visit(graph, root, walk);
        }
    }
}

void graph_matrix_bfs(const GraphMatrix *graph, GraphWalk *walk)
{
    graph_walk_init(walk, graph->vertex_count);
    for (int root = 0; root < graph->vertex_count; ++root)
    {
        if (walk->parent[root] != GRAPH_UNDISCOVERED)
        {
            continue;
        }
        int front = walk->length;
        graph_discover(walk, root, -1);
        while (front < walk->length)
        {
            int from = walk->order[front++];
            for (int to = 0; to < graph->vertex_count; ++to)
            {
                if (graph->weight[from][to] != GRAPH_INF && walk->parent[to] == GRAPH_UNDISCOVERED)
                {
                    graph_discover(walk, to, from);
                }
            }
        }
    }
}
```

邻接表版唯一的变化是把扫描矩阵的一整行改为沿邻接链枚举出邻接点。

```c
/* 只有内层枚举改为沿邻接链前进；发现时机、换根规则及
   BFS 复用 order 的待扩展后缀作队列的写法均与矩阵版相同。 */
static void graph_list_dfs_visit(const GraphList *graph, int from, GraphWalk *walk)
{
    for (int i = graph->first[from]; i != -1; i = graph->arcs[i].next)
    {
        int to = graph->arcs[i].to;
        if (walk->parent[to] == GRAPH_UNDISCOVERED)
        {
            graph_discover(walk, to, from);
            graph_list_dfs_visit(graph, to, walk);
        }
    }
}

void graph_list_dfs(const GraphList *graph, GraphWalk *walk)
{
    graph_walk_init(walk, graph->vertex_count);
    for (int root = 0; root < graph->vertex_count; ++root)
    {
        if (walk->parent[root] == GRAPH_UNDISCOVERED)
        {
            graph_discover(walk, root, -1);
            graph_list_dfs_visit(graph, root, walk);
        }
    }
}

void graph_list_bfs(const GraphList *graph, GraphWalk *walk)
{
    graph_walk_init(walk, graph->vertex_count);
    for (int root = 0; root < graph->vertex_count; ++root)
    {
        if (walk->parent[root] != GRAPH_UNDISCOVERED)
        {
            continue;
        }
        int front = walk->length;
        graph_discover(walk, root, -1);
        while (front < walk->length)
        {
            int from = walk->order[front++];
            for (int i = graph->first[from]; i != -1; i = graph->arcs[i].next)
            {
                int to = graph->arcs[i].to;
                if (walk->parent[to] == GRAPH_UNDISCOVERED)
                {
                    graph_discover(walk, to, from);
                }
            }
        }
    }
}
```

若要用显式栈复现递归 DFS，每个栈帧要保存下一条未检查的边，以便从子结点返回后接着检查。直接把所有邻接点一起压栈，不一定得到同样的发现边。

### 复杂度分析

全图遍历要初始化标记并选出各轮起点，这两步共 $\Theta(n)$。矩阵表示下，每访问一个顶点要扫描一整行，时间为 $\Theta(n^2)$。邻接表下，每个顶点访问一次，每个有效记录扫描一次（无向图每条边的两份记录都扫描），时间为 $\Theta(n+m)$。

包括结果在内需要 $\Theta(n)$ 空间。不计结果，递归 DFS 的峰值为 $\Theta(h)$，$h$ 是实际搜索树的最大根到叶顶点数，最坏为 $n$。本实现复用输出数组作 BFS 队列，不计输出时只需要常数额外空间。

## 生成树和最小生成树

### 遍历怎样得到生成树

若通信网只要求任意两个站点之间能互通，就不必保留所有备用链路。例如，$A,B,C$ 两两相连时，去掉 $AC$ 仍可经 $B$ 连通；再去掉任意一条边，就会出现孤立站点。保留全部顶点和最少必要连接，得到的就是一棵生成树。

图论中的**树**是连通且无环的无向图。无向连通图 $G$ 的**生成树**是包含 $G$ 全部顶点的一棵树，只使用 $G$ 中已有的边。若有 $n$ 个顶点，生成树恰有 $n-1$ 条边。树中任意两个顶点之间有且仅有一条简单路径，所以删去任意一条树边会断开连通性；加入一条原图的非树边，会与两端原有的路径构成环。这里的「极小连通」说的是不能再删边，不是在比较边权。

从任意顶点开始 DFS 或 BFS，每首次发现一个非根顶点 $v$，就保留发现它的边。上一节的 `parent[v]` 给出了这条边的另一个端点；`parent[v] == -1` 表示 $v$ 是一棵遍历树的根，不贡献边。每条发现边都把一个新顶点接到已发现的顶点上，因此不会成环；沿 `parent[]` 回退一定会到根，因此一个连通分量内得到一棵树。**树边不是遍历时检查过的所有边**：检查到已发现的顶点，不会产生新的树边。

![从同一个起点得到的 DFS 与 BFS 生成树](images/spanning-search.svg)

图中从 $A$ 出发、按字母次序考察邻接点，DFS 的发现次序为 $A,B,C,E,D$，BFS 为 $A,B,D,E,C$。关键区别是 $E$：DFS 从 $A$ 先走到 $B$，再沿 $BE$ 发现它；BFS 扫描 $A$ 的邻接点时就沿 $AE$ 发现了它。

对**同一个起点**，BFS 生成树中顶点 $v$ 的深度就是原图中从根到 $v$ 的最少边数；DFS 树中到 $v$ 的路径不一定最短。因此，以最长根到顶点路径的边数计，BFS 树高不超过 DFS 树高。图中两棵树的高度同为 $2$；若改用三角形 $A,B,C$，从 $A$ 出发的 BFS 树高度为 $1$，DFS 沿 $A,B,C$ 得到的树高度为 $2$。换了起点便不能用这个论证比较。

无向图若不连通，遍历一个分量后，从尚未发现的顶点重新开始。所有分量的生成树合在一起称为**生成森林**，有 $c$ 个连通分量就有 $c$ 个根、$n-c$ 条树边，孤立顶点本身就是一棵树。从已经填好的 `parent[]` 提取全部发现边，只需再扫描一次顶点，时间为 $\Theta(n)$；得到 `parent[]` 的遍历代价仍取决于图的存储方式。

### 怎样判断贪心选边是安全的

若边权表示连接两个站点的施工费用，生成树之间就有了优劣：无向带权连通图中，边权和最小的生成树称为**最小生成树**（minimum spanning tree，MST）。非连通图没有生成树；在每个连通分量各选一棵最小生成树，得到**最小生成森林**（minimum spanning forest，MSF）。不能任意省掉某个分量的边来减少总权值，因为这个分量内部仍须连通。

选取全图最轻的 $n-1$ 条边不一定能连通所有顶点。例如三角形的边权为 $1,2,3$，另一个顶点只有一条权为 $10$ 的边接入三角形；若只选最轻的三条边，就会在三角形里形成环，并留下第四个顶点。为了保证贪心选择不妨碍后续完成，需要先明确比较哪些边。

把顶点分成非空的两侧 $S$ 和 $V\setminus S$，称为一个**割**；两端分别在两侧的边叫**跨割边**。

设在一个连通分量内，已经选中的边集 $F$ 能扩充为某棵最小生成树，而且 $F$ 中没有边跨过当前的割。那么，任取一条最轻跨割边 $e$，$F\cup\{e\}$ 仍能扩充为一棵最小生成树。这就是这里所用的**割性质**。

证明用一次交换。取包含 $F$ 的一棵最小生成树 $T$。下图左侧画出加入 $e$ 后的环，右侧画出删去 $f$ 后保留下来的树。

![割性质的一次交换](images/graph-mst-cut.svg)

1. 若 $e$ 已在 $T$ 中，无须修改：$T$ 已经包含 $F\cup\{e\}$。
2. 若 $e$ 不在 $T$ 中，加入它就会与两端之间原有的唯一简单路径形成一个环。图中，$e$ 连接 $A$ 与 $D$，树中原有的路径是 $A,B,C,D$。这条路径从割的一侧走到另一侧，必经过另一条跨割边 $f$，图中就是 $BC$。由于 $F$ 中没有跨割边，$f\notin F$。
3. 删去 $f$ 后，原来经过 $f$ 的路线仍可沿环的其余边绕行；图中 $B$ 和 $C$ 改走 $B,A,D,C$。因此图仍连通，且唯一的环已消失，得到的仍是包含 $F\cup\{e\}$ 的生成树。

由于 $e$ 是最轻跨割边，$w(e)\le w(f)$。图中两条边的权都是 $4$；一般地，总权值变化为 $w(e)-w(f)\le 0$。原树 $T$ 已经最优，故交换后的树也是最小生成树。

这个论证只比较权值，不要求权值为正。若有多条并列最轻跨割边，任选一条都安全；但不同的选法可能得到不同的边集。**最优总权值相同，不代表最小生成树唯一**；反过来，仅有同权边也不必然导致多个最优解。

### Prim 算法：从一个顶点向外扩张

#### 算法思想

Prim（普里姆）从任意一个顶点出发，把已纳入当前树的顶点记为 $U$。每轮考察割 $(U,V\setminus U)$，挑一条最轻跨割边，把它的树外端点接入。当前分量的已选边都在 $U$ 内，割性质保证这一步是安全的。如果再无跨割边，当前分量已经完成；若还有树外顶点，就从其中任取一个作为下一棵树的根。

每轮从头重查整个割会重复比较不少边。对每个树外顶点 $v$，用 `best[v]` 记从 $U$ 连到 $v$ 的最小边权，用 `from[v]` 记这条边的树内端点；若没有这样的边，`best[v]` 为 `GRAPH_INF`。这样，比较各个树外顶点的 `best` 就能找到全局最轻跨割边。新顶点 $u$ 纳入后，只需扫描邻接矩阵的第 $u$ 行：此前留存的候选仍然有效，只有 $u$ 新带来的边可能更好。这里比较的是**单条边的权值**，不累加从根到 $u$ 的距离。

![课件六顶点带权图及 Prim 选出的树](images/graph-mst-prim.svg)

左图保留全部候选边，右图只保留 Prim 从顶点 $0$ 出发选中的边。例如，从 $2$ 新接入的 $2$–$1$（权 $5$）替换了此前 $0$–$1$（权 $10$）这个候选，随后却先走权更小的 $2$–$4$。下表以 $u\!:\!w$ 表示「当前最轻的接入边来自 $u$，权为 $w$」，`—` 表示仍没有接入边，`✓` 表示顶点已纳入。

| 本轮纳入的点（所用边） | $U$ | $0$ | $1$ | $2$ | $3$ | $4$ | $5$ |
| --- | --- | --- | --- | --- | --- | --- | --- |
| $0$（根） | $\{0\}$ | ✓ | $0:10$ | $0:3$ | — | — | — |
| $2$（$0$–$2$） | $\{0,2\}$ | ✓ | $2:5$ | ✓ | — | $2:2$ | — |
| $4$（$2$–$4$） | $\{0,2,4\}$ | ✓ | $2:5$ | ✓ | $4:7$ | ✓ | $4:17$ |
| $1$（$2$–$1$） | $\{0,1,2,4\}$ | ✓ | ✓ | ✓ | $4:7$ | ✓ | $4:17$ |
| $3$（$4$–$3$） | $\{0,1,2,3,4\}$ | ✓ | ✓ | ✓ | ✓ | ✓ | $3:11$ |
| $5$（$3$–$5$） | $\{0,1,2,3,4,5\}$ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |

共用边权 $3+2+5+7+11=28$。注意依次选中的边权不必递增：刚纳入顶点 $2$，才出现权为 $2$ 的接入候选。

#### 接口约定

| 主题 | 约定 |
| --- | --- |
| 输出对象与有效区间 | Prim 和 Kruskal 都写入调用者提供的 `GraphSpanningForest`。仅 `edges[0..edge_count)` 有效，按选边顺序存放。不保存借用指针，也不分配堆内存。 |
| 分量计数 | `component_count` 计入孤立顶点。 |
| 总权 | `total_weight` 为所有选中边的权值之和。 |
| 容量与溢出 | 森林最多有 `GRAPH_CAPACITY - 1` 条边。输入边权在 32 位有符号整数范围内，合计至多 31 条边不会使 `int64_t` 溢出。 |
| 输入要求 | `graph_prim_forest` 接受已经构造好的**无向** `GraphMatrix`，不修改输入。 |
| 同权规则 | 同权候选优先接入编号更小的顶点；对同一个候选顶点，保留最先发现的同权边。 |
| 断开与空图 | 断开不是错误。每次从最小编号的剩余顶点重启。空图得到零个分量、零条边与总权 $0$；非空图中每个孤立顶点产生一个分量，但不写入边。 |

#### 代码实现

```c
typedef struct
{
    GraphEdge edges[GRAPH_CAPACITY - 1];
    int edge_count;
    int component_count;
    int64_t total_weight;
} GraphSpanningForest;

void graph_prim_forest(const GraphMatrix *graph, GraphSpanningForest *forest)
{
    int vertex_count = graph->vertex_count;
    bool included[GRAPH_CAPACITY] = {false};
    int64_t best[GRAPH_CAPACITY];
    int from[GRAPH_CAPACITY];
    for (int v = 0; v < vertex_count; ++v)
    {
        best[v] = GRAPH_INF;
        from[v] = -1;
    }
    forest->edge_count = 0;
    forest->component_count = 0;
    forest->total_weight = 0;

    for (int i = 0; i < vertex_count; ++i)
    {
        int u = -1;
        for (int v = 0; v < vertex_count; ++v)
        {
            if (!included[v] && (u == -1 || best[v] < best[u]))
            {
                u = v;
            }
        }
        included[u] = true;
        if (from[u] == -1)
        {
            ++forest->component_count;
        }
        else
        {
            forest->edges[forest->edge_count++] = (GraphEdge){from[u], u, (int)best[u]};
            forest->total_weight += best[u];
        }

        for (int v = 0; v < vertex_count; ++v)
        {
            if (!included[v] && graph->weight[u][v] < best[v])
            {
                best[v] = graph->weight[u][v];
                from[v] = u;
            }
        }
    }
}
```

`best[v] == GRAPH_INF` 的顶点仍参与下标选择，但只有所有剩余候选均为 `GRAPH_INF` 时才会被选中。这时 `from[v]` 仍是 `-1`，表示启动新的一棵树，不会把不存在的边写入结果。

#### 复杂度分析

每轮定位下一顶点要扫描 $n$ 个候选；纳入顶点和写出选中的边只需 $O(1)$，但维护下一轮候选还须扫描矩阵的一整行。共纳入 $n$ 个顶点，时间为 $\Theta(n^2)$，候选数组和纳入标记占 $\Theta(n)$ 的辅助空间（不计输入和输出，按顶点数计）。矩阵实现适合本来就以矩阵存图的情形，尤其是稠密图。若改用邻接表和支持减小键值的二叉堆，只需按实际存在的边更新候选；计入所有顶点时，时间上界为 $O((n+m)\log n)$（$n\ge 2$），连通图可写为 $O(m\log n)$。

### Kruskal 算法：从轻到重合并森林

#### 算法思想

Kruskal（克鲁斯卡尔）不预先指定根，而是一开始把每个顶点当成一棵树，从轻到重检查原图的边。若一条边的两个端点处于不同的树，加入该边会把两棵树合并；若端点已经在同一棵树，就已有一条路径相连，再加边只会形成环，必须跳过。连通图选满 $n-1$ 条边便可停止；非连通图则扫描到末尾。此时若原图还有一条边跨越结果森林的两棵树，它被检查时也一定跨越两棵树，不可能被跳过。因此结果森林不会漏连原图的任何分量。

对一条即将接受的边 $uv$，取当前 $u$ 所在树的全部顶点为割的一侧。此前选好的边不跨这个割。若有更轻的跨割边，检查它时两端也一定分属不同树，因为选边过程只合并、不拆分；它早应被接纳，和现在仍跨割矛盾。因此 $uv$ 是最轻跨割边之一，应用割性质可知它能够保留在某个最优解中。

![课件带相同边权的 Kruskal 输入图及另一棵最小生成树](images/graph-mst-kruskal.svg)

左图的 $1$–$2$–$3$ 三角形有两条权为 $6$ 的边。下表先检查 $1$–$3$，因此之后跳过 $2$–$3$；右图展示相反的检查次序所得到的另一棵最小生成树：保留 $2$–$3$ 而不是 $1$–$3$，总权值不变。

| 检查的边（权） | 动作 | 检查后的各棵树（以顶点集合表示） |
| --- | --- | --- |
| 初始 | — | $\{0\},\{1\},\{2\},\{3\},\{4\},\{5\}$ |
| $1$–$2$（$5$） | 加入 | $\{0\},\{1,2\},\{3\},\{4\},\{5\}$ |
| $1$–$3$（$6$） | 加入 | $\{0\},\{1,2,3\},\{4\},\{5\}$ |
| $2$–$3$（$6$） | 跳过 | $\{0\},\{1,2,3\},\{4\},\{5\}$ |
| $0$–$5$（$10$） | 加入 | $\{0,5\},\{1,2,3\},\{4\}$ |
| $1$–$5$（$11$） | 加入 | $\{0,1,2,3,5\},\{4\}$ |
| $3$–$5$（$14$） | 跳过 | $\{0,1,2,3,5\},\{4\}$ |
| $3$–$4$（$18$） | 加入 | $\{0,1,2,3,4,5\}$ |

选中 $5$ 条边后即可停止，无须检查剩余权值为 $19,21,33$ 的边。总权值为 $5+6+10+11+18=50$。注意需要的是「选中 $n-1$ 条边」，而不是「只检查 $n-1$ 条边」。

#### 用并查集判断两端是否连通

如果为每个顶点存一个直接的分量编号，合并两个分量时就得扫描顶点、改写其中一个分量所有成员的编号。**并查集**（disjoint set union，DSU）改为给每个集合保留一个代表，让顶点沿父指针找到代表，而不要求成员都直接指向代表。初始每个顶点自成集合，根的父指针指向自己。查询（find）比较两个根，合并（union）则把一个根接到另一个根上。

为避免父指针链过长，合并时把较小集合的根挂到较大集合的根下，查询时把经过的结点指向它的祖父，缩短以后查询的路径。比如先合并 $1$ 与 $2$ 得到 $2\to1$，合并 $3$ 与 $4$ 得到 $4\to3$；再把根 $3$ 接到根 $1$ 下，查询 $4$ 经过 $4\to3\to1$ 时可直接改成 $4\to1$。这些指针只用于识别集合，**不是生成森林的边**；生成森林须另行保存实际选中的输入边。

#### 接口约定

`graph_kruskal_forest_sorted` 接受无向图的边数组：每条边只出现一次，端点下标有效，无自环和重边，`vertex_count` 在 `0..GRAPH_CAPACITY` 内。`edges[0..edge_count)` 必须已按权值非降序排列，同权边以输入次序处理；若 `edge_count == 0`，`edges` 可为 `NULL`。本函数不排序、不修改输入数组，断开或空图时仍返回完整的最小生成森林，与 Prim 的结果契约相同。

如果原数组无序，可以由调用者在调用前排序。C 标准库的 `qsort` 会原地重排调用者交给它的数组；若原顺序仍有用途，应先复制再排序。`qsort` 不保证稳定性，C11 也不规定其时间复杂度；若要确定同权时的选边次序，可在比较器中把端点作为次关键字。比较权值时用关系比较，不要用 `a->weight - b->weight`，因为差值可能溢出。

#### 代码实现

```c
typedef struct
{
    int parent[GRAPH_CAPACITY];
    int size[GRAPH_CAPACITY];
} MstDsu;

static int mst_dsu_find(MstDsu *dsu, int v)
{
    while (v != dsu->parent[v])
    {
        dsu->parent[v] = dsu->parent[dsu->parent[v]];
        v = dsu->parent[v];
    }
    return v;
}

static bool mst_dsu_join(MstDsu *dsu, int u, int v)
{
    u = mst_dsu_find(dsu, u);
    v = mst_dsu_find(dsu, v);
    if (u == v)
    {
        return false;
    }
    if (dsu->size[u] < dsu->size[v])
    {
        int temp = u;
        u = v;
        v = temp;
    }
    dsu->parent[v] = u;
    dsu->size[u] += dsu->size[v];
    return true;
}

void graph_kruskal_forest_sorted(int vertex_count, const GraphEdge *edges, int edge_count,
                                 GraphSpanningForest *forest)
{
    MstDsu dsu;
    for (int v = 0; v < vertex_count; ++v)
    {
        dsu.parent[v] = v;
        dsu.size[v] = 1;
    }
    forest->edge_count = 0;
    forest->component_count = vertex_count;
    forest->total_weight = 0;

    for (int i = 0; i < edge_count && forest->component_count > 1; ++i)
    {
        GraphEdge edge = edges[i];
        if (mst_dsu_join(&dsu, edge.from, edge.to))
        {
            forest->edges[forest->edge_count++] = edge;
            forest->total_weight += edge.weight;
            --forest->component_count;
        }
    }
}
```

只有根的 `size` 需要保持准确。每次合并恰好减少一个分量，所以 `component_count` 到达 $1$ 时，已经选中 $n-1$ 条边。其他情况下，包括若干孤立顶点没有边可接的情况，到达数组末尾即结束。

#### 复杂度分析

边已经有序，定位下一条待检查边只需 $O(1)$。按大小合并并配合路径减半后，并查集每次操作的均摊时间为 $O(\alpha(n))$，其中 $\alpha$ 是增长极慢的反阿克曼函数。初始化花费 $\Theta(n)$；最多检查 $m$ 条边，故有序核心的时间为 $O(n+m\alpha(n))$，并查集占 $\Theta(n)$ 的辅助空间（不计输入和输出，按顶点数计）。

若边无序，总代价还要加上排序：使用保证最坏 $O(m\log m)$ 的比较排序时，合计为 $O(n+m\log(m+1))$（$m=0$ 时只有初始化）。不能把这条排序界直接当成 C11 `qsort` 的保证。相较于每次重新扫描未检查的边找最轻者，先排序避免了反复定位；相较于给分量的所有成员改编号，并查集避免了每次合并扫描所有顶点。输入是稀疏图、尤其已经以边数组给出时，Kruskal 不必建立或扫描 $n\times n$ 的矩阵。

### 最小生成树不是最短路径树

| 比较项 | 最小生成树 | 最短路径树 |
| --- | --- | --- |
| 优化目标 | 所选边的权值总和最小 | 从固定源点到每个可达顶点的树上距离都等于原图最短距离 |
| 源点 | 不参与目标；Prim 的起点只影响构造过程 | 是问题输入；换源点可能改变最优路径 |
| 典型用途 | 最低总造价连通各站点 | 确定从同一个站点到各站点的最短路线 |

设三角形中 $AB=2,BC=2,AC=3$。最小生成树选 $AB,BC$，总权为 $4$，但在这棵树上从 $A$ 到 $C$ 要走权为 $4$ 的路径。以 $A$ 为源点的最短路径树选 $AB,AC$，保证到 $C$ 的距离为 $3$，其边权总和却为 $5$。这也解释了为什么 Prim 的 `best` 只存跨割的单条边权，而下一节的最短路径算法要比较从源点累加的路径长度。

## 最短路径

从一座城市到另一座城市，直达不一定最省时；经过两次换乘，也可能比走一条拥堵的直达线路快。在带权图中，**路径长度**在本节指路径上各边的权值之和，不是经过的边数；在可行路线中，长度最小的就是**最短路径**。以下以有向图为例，无向边可以看成两条方向相反、权值相同的弧。

| 要求 | 本节算法 | 适用范围 |
| --- | --- | --- |
| **单源最短路径**：固定一个源点，求它到各顶点的最短路径 | Dijkstra | 所有边权非负，允许零权边 |
| **全源最短路径**：求任意有序顶点对之间的最短路径 | Floyd–Warshall（简称 Floyd） | 允许负权边；有负权环时可识别受影响的点对 |

先分清三种容易混淆的情况：没有边、没有路线和距离为 $0$。例如，图中只有 $0\to1$（权值 $0$）和 $1\to2$（权值 $4$）两条边。虽然 `weight[0][2]` 是 `GRAPH_INF`，$0$ 仍可经 $1$ 到达 $2$，距离为 $4$；反过来，$2$ 到 $0$ 没有路线，距离为 $\infty$。$0$ 到 $1$ 的距离是 $0$，不能把这条边当作不存在。

$0$ 到自身不必走任何边，空路径长 $0$。本章的**存储矩阵**记录直接的边，用 $\infty$ 表示无边；简单图没有自环，所以对角线也记 $\infty$。本节的**距离矩阵**记录点对之间的距离，对角线初值为 $0$，表示不走任何边；二者不是同一张表。

### 单源最短路径：Dijkstra

#### 算法思想

从源点沿所有路线试走，会反复计算相同的前缀。Dijkstra 的做法是为每个顶点保留目前找到的最短路线，只在发现更短的路线时替换它。记源点为 $s$，已确定最短距离的顶点集合为 $S$。

**循环不变式**是每轮开始时都成立的性质。这里的不变式是：**$S$ 中每个顶点的 `distance` 已是从 $s$ 出发的最短距离；对于未确定顶点 $v$，`distance[v]` 是目前已找到的最短路线长度，此时只允许 $S$ 中的顶点作中转。若不存在符合条件的路线，则记为 $\infty$。**

初始时 $S$ 为空，算法直接选取距离为 $0$ 的源点。确定源点并检查它的出边后，未确定顶点的候选恰好来自直达边，满足上述不变式。

此后每轮从未确定顶点中选取暂定距离最小的 $u$。为什么可以确定它？假设有一条从 $s$ 到 $u$ 的路线比 `distance[u]` 更短，沿它找到第一个不在 $S$ 中的顶点 $x$。

从 $s$ 到 $x$ 的这段前缀，除 $x$ 外的顶点都在 $S$ 中。它的中转点满足不变式的限制，所以这段前缀是 `distance[x]` 所代表的最小值的一个候选，`distance[x]` 不大于前缀长度。又因为边权非负，前缀不长于整条路线。既然整条路线比 `distance[u]` 短，就有 `distance[x] < distance[u]`，与选 $u$ 的规则矛盾。

确定 $u$ 后，检查它指向未确定顶点 $v$ 的每条边。如果 `distance[u] + weight[u][v]` 小于 `distance[v]`，就缩短暂定距离并把 $v$ 的前驱记为 $u$。这种利用一条边改进距离的操作叫**松弛**。

为什么只需检查从 $u$ 出发的边？按最后一步看，任何内部顶点都在更新后的 $S$ 中的非空候选路线，最后一条边的起点都在 $S$ 中。若起点此前已确定，它的最短距离已经用于松弛；若起点是刚确定的 $u$，本轮就会处理。因此下一轮仍满足不变式。

每轮选出的 `distance[u]` 不大于其余暂定距离，而用非负边权松弛得到的新候选也不小于 `distance[u]`。因此确定距离的顺序是**非递减**的；有零权边时，相邻两轮确定的距离可以相等。若未确定顶点的暂定距离全为 $\infty$，以后也不会找到路线，算法就此停止。

不要将这一步与 Prim 的选点规则混用。

| 算法 | 选择下一个顶点时比较什么 | 要得到什么 |
| --- | --- | --- |
| Prim | 连接到树上的一条边的权值 | 总边权尽量小的生成树 |
| Dijkstra | 从固定源点走到该顶点的累计距离 | 源点到每个可达顶点的最短路径 |

例如，已知源点到 $u$ 要花 $10$，而 $u\to v$ 的边权为 $50$，经 $u$ 到 $v$ 的候选值是 $60$，不能只拿最后一条边的 $50$ 与其他路线比较。

![从顶点 0 出发的 Dijkstra 示例，突出到顶点 5 的最短路径](images/graph-shortest-dijkstra.svg)

图中顶点 $1$ 虽然有边通往 $2$，但没有任何从 $0$ 到 $1$ 的路线。以下从 $0$ 出发；每行表示确定该行顶点并完成松弛后的快照。`—` 表示没有前驱，距离和前驱均按顶点 $0,1,2,3,4,5$ 的顺序排列。

| 本轮确定 | 距离 | 前驱 |
| --- | --- | --- |
| 初始化 | $(0,\infty,\infty,\infty,\infty,\infty)$ | `(—, —, —, —, —, —)` |
| $0$ | $(0,\infty,10,\infty,30,100)$ | `(—, —, 0, —, 0, 0)` |
| $2$ | $(0,\infty,10,60,30,100)$ | `(—, —, 0, 2, 0, 0)` |
| $4$ | $(0,\infty,10,50,30,90)$ | `(—, —, 0, 4, 0, 4)` |
| $3$ | $(0,\infty,10,50,30,60)$ | `(—, —, 0, 4, 0, 3)` |
| $5$ | $(0,\infty,10,50,30,60)$ | `(—, —, 0, 4, 0, 3)` |

例如，确定 $4$ 时，到 $3$ 的暂定距离从 $60$ 改为 $30+20=50$；确定 $3$ 时，又把到 $5$ 的暂定距离从 $90$ 改为 $50+10=60$。从 $5$ 沿前驱倒走，得到 $5\to3\to4\to0$；反转就是图中突出显示的最短路径。

![负权边破坏 Dijkstra 贪心选择的反例](images/graph-shortest-negative.svg)

负权边会破坏「前缀不长于整条路线」这个条件。图中从 $A$ 出发，Dijkstra 会先以距离 $2$ 确定 $B$，再以距离 $4$ 确定 $C$；等到以距离 $8$ 确定 $D$ 时，才发现经 $D$ 到 $B$ 的长度其实是 $8-7=1$，到 $C$ 的最短长度也只有 $1+2=3$。图中没有环，错误只由一条负权边造成。

#### 接口约定

- `graph_dijkstra` 读取已经构建的邻接矩阵，写入调用者提供的 `GraphDijkstra`。源点下标越界或图中有任意负权边时返回 `false`，且不修改输出；负权边是否从源点可达不影响这一检查。
- 成功后，仅下标在 `[0, vertex_count)` 内的结果有效。不可达距离为 `GRAPH_INF`。不可达顶点和源点的前驱为 `-1`；其余顶点的前驱是路径上紧邻其前的顶点。距离相等时保留先找到的路线，不枚举所有最短路径。
- `graph_dijkstra_path` 接受成功计算的结果和合法的终点下标，向调用者提供的、至少能容纳 `GRAPH_CAPACITY` 个顶点的数组写入路径，返回顶点个数。源点到自身返回 `1`，不可达则返回 `0` 且不写数组。

#### 代码实现

源点自身从距离 $0$ 开始，其余顶点暂记不可达。算法首轮确定源点并向外松弛，所得状态与直接用源点一行的边权初始化相同。`GRAPH_INF` 只用来标记不存在的边或路线，从不参加加法。在本章的顶点容量和边权范围内，有限候选距离可用 `int64_t` 精确表示。

```c
typedef struct
{
    int vertex_count;
    int source;
    int64_t distance[GRAPH_CAPACITY];
    int predecessor[GRAPH_CAPACITY];
} GraphDijkstra;

static int graph_path_from_predecessors(int source, int target, const int predecessor[], int path[])
{
    int length = 0;
    for (int vertex = target; vertex != source; vertex = predecessor[vertex])
    {
        path[length++] = vertex;
    }
    path[length++] = source;

    for (int i = 0, j = length - 1; i < j; ++i, --j)
    {
        int vertex = path[i];
        path[i] = path[j];
        path[j] = vertex;
    }
    return length;
}

bool graph_dijkstra(const GraphMatrix *graph, int source, GraphDijkstra *result)
{
    int n = graph->vertex_count;
    if (source < 0 || source >= n)
    {
        return false;
    }
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (graph->weight[i][j] < 0)
            {
                return false;
            }
        }
    }

    result->vertex_count = n;
    result->source = source;
    bool settled[GRAPH_CAPACITY] = {false};
    for (int v = 0; v < n; ++v)
    {
        result->distance[v] = GRAPH_INF;
        result->predecessor[v] = -1;
    }
    result->distance[source] = 0;

    for (int round = 0; round < n; ++round)
    {
        int u = -1;
        int64_t best = GRAPH_INF;
        for (int v = 0; v < n; ++v)
        {
            if (!settled[v] && result->distance[v] < best)
            {
                best = result->distance[v];
                u = v;
            }
        }
        if (u == -1)
        {
            break;
        }
        settled[u] = true;

        for (int v = 0; v < n; ++v)
        {
            int64_t weight = graph->weight[u][v];
            if (!settled[v] && weight != GRAPH_INF)
            {
                int64_t candidate = best + weight;
                if (candidate < result->distance[v])
                {
                    result->distance[v] = candidate;
                    result->predecessor[v] = u;
                }
            }
        }
    }
    return true;
}

int graph_dijkstra_path(const GraphDijkstra *result, int target, int path[GRAPH_CAPACITY])
{
    if (result->distance[target] == GRAPH_INF)
    {
        return 0;
    }
    return graph_path_from_predecessors(result->source, target, result->predecessor, path);
}
```

#### 复杂度分析

设 $n$ 为顶点数，$m$ 为边数。矩阵实现每轮花 $O(n)$ 选点，再用 $O(n)$ 扫描一行作松弛。非负权输入的矩阵预检也是 $\Theta(n^2)$，所以成功计算总时间为 $\Theta(n^2)$；距离、前驱和标记数组占用 $\Theta(n)$ 空间，不计输入矩阵。恢复一条含 $\ell$ 个顶点的路径需要 $\Theta(\ell)$ 时间，除输出数组外只需常数空间。

若图很稀疏，邻接表只扫描实际存在的边，用支持更新键值的二叉堆按暂定距离选点，可将时间降为 $O((n+m)\log n)$。而在稠密图上，扫描实现没有堆操作的对数开销，也直接适配邻接矩阵。

### 全源最短路径：Floyd–Warshall

带「选读」的小节在初读时可以跳过，课程通常只要求图中没有负权环的情形。

#### 算法思想

如果需要反复查询任意两点，非负权图可以对每个源点各做一次 Dijkstra。但对 $a\to c$ 和 $b\to c$ 这样的不同查询，算法有机会复用同一段路线。Floyd 的**动态规划**做法是限制能用哪些中间顶点，再逐轮放宽这个限制，而不是按某个源点的距离为顶点排序。

设 $D^{(k)}[i][j]$ 表示仅允许顶点 $0$ 到 $k-1$ 作内部顶点时的最短距离。初始化时不允许中转，非对角元素取直达边权（无边为 $\infty$），对角元素取 $0$。在没有负权环时，允许经过 $k$ 后，最短路线可以不经过 $k$，也可以在 $k$ 处分成两段；可以选取不重复绕环的最短路线，所以无需在同一轮反复经过 $k$。由此得到递推式：

$$
D^{(k+1)}[i][j]
=\min\bigl(D^{(k)}[i][j],\ D^{(k)}[i][k]+D^{(k)}[k][j]\bigr).
$$

只有前后两段均可达，第二项才有意义。$k$ 必须放在最外层：完成一轮后，所有点对才共同获得使用新中间顶点的资格。没有负权环时 `distance[k][k]` 为 $0$，因此本轮不会缩短 `distance[i][k]` 或 `distance[k][j]`，可直接在同一张距离表中更新。

![Floyd 示例：a、b、c 之间带权的有向边](images/graph-shortest-floyd.svg)

图中 $a\to c$ 有一条权值为 $11$ 的直达边，而 $c\to b$ 没有直达边。依次放开 $a,b,c$ 作中转，距离表如下。表中每组三元组都是该行到 $a,b,c$ 的距离。

| 允许作中转的顶点 | $a$ 行 | $b$ 行 | $c$ 行 |
| --- | --- | --- | --- |
| 无 | $(0,4,11)$ | $(6,0,2)$ | $(3,\infty,0)$ |
| $a$ | $(0,4,11)$ | $(6,0,2)$ | $(3,7,0)$ |
| $a,b$ | $(0,4,6)$ | $(6,0,2)$ | $(3,7,0)$ |
| $a,b,c$ | $(0,4,6)$ | $(5,0,2)$ | $(3,7,0)$ |

放开 $a$ 后，$c$ 可以经 $a$ 到 $b$，长度是 $3+4=7$。放开 $b$ 后，$a$ 到 $c$ 改走 $a\to b\to c$，长度是 $4+2=6$；最后，$b$ 到 $a$ 也从直达的 $6$ 改为 $2+3=5$。

为恢复路径，`predecessor[i][j]` 记录从 $i$ 出发走到 $j$ 时，$j$ 的前一个顶点。若经 $k$ 的两段拼起来更短，新路线的最后一步属于 $k\to j$ 这一段，因此复制 `predecessor[k][j]`，不能一律记录 $k$。例如恢复 $a$ 到 $c$ 的路线时，在同一行依次查出 $c$ 的前驱 $b$、$b$ 的前驱 $a$，再反转得到 $a\to b\to c$。

#### 选读：负权环与不可达

一条负权边不一定有问题，但如果能回到起点且绕一圈的总权值为负，就可以重复绕行，让路线越来越短。这里允许比较经过环的路线；若限定顶点不得重复，那是另一个问题。设 $0\to1$ 的权值为 $2$，$1\to2$ 为 $-4$，$2\to1$ 为 $1$，$2\to3$ 为 $5$，顶点 $4$ 孤立。每绕一圈 $1\to2\to1$ 就减少 $3$，所以从 $0$ 到 $3$ 没有有限的最短距离。不过，从 $0$ 出发不能绕环后回到 $0$，因此 $0$ 到自身的距离仍为 $0$；$0$ 到 $4$ 则是不可达。

| 点对状态 | 含义 | 距离表示 |
| --- | --- | --- |
| 不可达 | 一条路线也没有 | $+\infty$，`GRAPH_INF` |
| 有限最短距离 | 有路线，而且存在一条达到最小值 | 实际整数，可以为负、零或正 |
| 受负权环影响 | 有路线，但长度可任意减小 | $-\infty$，`GRAPH_NEG_INF` |

完成松弛后，若 `distance[k][k] < 0`，就找到了一个可以从 $k$ 出发再回到 $k$ 的负权闭合路线。只要 $i$ 能到达这样的 $k$、$k$ 又能到达 $j$，$(i,j)$ 就受负权环影响；不能把整个结果矩阵判为无效。无向图的一条负权边可以来回走，本节把它视为两条反向弧构成的负权环。Bellman–Ford 也能在**单源**问题中检测从源点可达的负权环，但任何算法都不能为受影响的点对给出一条有限的最短路径。

#### 接口约定

- `graph_floyd` 读取已经构建的邻接矩阵，写入调用者提供的 `GraphFloyd`，接受非负或负权边。仅 `[0, vertex_count)` 范围内的行、列有效；上表的三个结果状态直接通过 `distance[i][j]` 区分。只有有限且两端不同的点对有可用的前驱；其余前驱为 `-1`。
- `graph_floyd_path` 接受计算后的结果和合法的起点、终点，并向至少能容纳 `GRAPH_CAPACITY` 个顶点的输出数组写入一条最短路径。返回路径中的顶点个数；有限的同点查询返回 `1`。不可达或受负权环影响时返回 `0` 且不写数组。距离相等时不替换路线。
- 两种算法都不分配堆存储。计算距离和之前先排除 `GRAPH_INF`。本章顶点容量和边权范围保证简单路径、简单环以及两段这类路线的权值和都能由 `int64_t` 精确表示，且不会与两个无穷标记重合。

#### 选读：为什么加法不会溢出

受负权环影响的暂存距离可能因原地松弛反复叠加而降得很低，因此加法在下溢前截到 `INT64_MIN`。每个非 `GRAPH_INF` 的暂存值都不小于某条实际路线的长度；截断负和只会抬高其记录值，不会凭空制造负权闭合路线。

反过来，简单路径和简单负权环的边数在容量内，其权值不会超过表示范围。沿递推把它们分成两段，松弛所得的记录值不大于这些路线的实际长度，因而不会漏掉可达性或负权环。标记阶段才把所有受影响点对的距离统一写成 `GRAPH_NEG_INF`，并清除它们的前驱。

#### 代码实现

```c
#define GRAPH_NEG_INF INT64_MIN

typedef struct
{
    int vertex_count;
    int64_t distance[GRAPH_CAPACITY][GRAPH_CAPACITY];
    int predecessor[GRAPH_CAPACITY][GRAPH_CAPACITY];
} GraphFloyd;

static int64_t graph_distance_add(int64_t a, int64_t b)
{
    if (b > 0 && a >= GRAPH_INF - b)
    {
        return GRAPH_INF;
    }
    if (b < 0 && a < INT64_MIN - b)
    {
        return INT64_MIN;
    }
    return a + b;
}

void graph_floyd(const GraphMatrix *graph, GraphFloyd *result)
{
    int n = graph->vertex_count;
    result->vertex_count = n;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            int64_t weight = graph->weight[i][j];
            result->distance[i][j] = i == j ? 0 : weight;
            result->predecessor[i][j] = i != j && weight != GRAPH_INF ? i : -1;
        }
    }

    for (int k = 0; k < n; ++k)
    {
        for (int i = 0; i < n; ++i)
        {
            if (result->distance[i][k] == GRAPH_INF)
            {
                continue;
            }
            for (int j = 0; j < n; ++j)
            {
                int64_t right = result->distance[k][j];
                if (right != GRAPH_INF)
                {
                    int64_t candidate = graph_distance_add(result->distance[i][k], right);
                    if (candidate < result->distance[i][j])
                    {
                        result->distance[i][j] = candidate;
                        result->predecessor[i][j] = result->predecessor[k][j];
                    }
                }
            }
        }
    }

    bool negative_cycle[GRAPH_CAPACITY];
    for (int k = 0; k < n; ++k)
    {
        negative_cycle[k] = result->distance[k][k] < 0;
    }
    for (int k = 0; k < n; ++k)
    {
        if (!negative_cycle[k])
        {
            continue;
        }
        for (int i = 0; i < n; ++i)
        {
            if (result->distance[i][k] == GRAPH_INF)
            {
                continue;
            }
            for (int j = 0; j < n; ++j)
            {
                if (result->distance[k][j] != GRAPH_INF)
                {
                    result->distance[i][j] = GRAPH_NEG_INF;
                    result->predecessor[i][j] = -1;
                }
            }
        }
    }
}

int graph_floyd_path(const GraphFloyd *result, int source, int target, int path[GRAPH_CAPACITY])
{
    int64_t distance = result->distance[source][target];
    if (distance == GRAPH_INF || distance == GRAPH_NEG_INF)
    {
        return 0;
    }
    return graph_path_from_predecessors(source, target, result->predecessor[source], path);
}
```

标记前先记录哪些对角元素已经为负；标记过程中，`GRAPH_NEG_INF` 仍表示可达，所以用 `!= GRAPH_INF` 判断可达性不会被覆盖操作破坏。前驱只在严格缩短时改写；否则，连形如「经终点自身中转」的等长候选也可能覆盖有效前驱。

#### 复杂度分析

初始化处理 $\Theta(n^2)$ 个矩阵元素。逐轮松弛时，每个中间顶点最多处理 $n^2$ 个有序点对，最坏时间为 $\Theta(n^3)$；标记受负权环影响的点对也最多用 $O(n^3)$ 时间。距离和前驱矩阵占用 $\Theta(n^2)$ 空间，除此之外只需 $O(n)$ 的负对角元素标记。恢复一条含 $\ell$ 个顶点的路径仍需 $\Theta(\ell)$ 时间和常数额外空间。

## 拓扑排序

### AOV 网与拓扑序

如果数据结构课要求先学程序设计和离散数学，排课时就不能只按课程编号排列；但只要没有先修关系，某些课程可以交换顺序。**AOV 网**（Activity on Vertex）用顶点表示活动，用有向边 $u\to v$ 表示必须先完成 $u$，才能开始 $v$。边表达的是约束，而不是要求这两项活动在安排中相邻。

**拓扑序**是包含所有顶点且每个顶点恰好出现一次的线性序列，满足对每条边 $u\to v$，$u$ 都排在 $v$ 前面。拓扑序中的相邻顶点之间不必有边；拓扑排序也不是按顶点编号或权值排序。

![菱形依赖图和含有向环的依赖图](images/graph-dag-aov.svg)

左图中 $B$ 和 $C$ 只需在 $A$ 之后、$D$ 之前，不必规定两者的先后，所以 $A,B,C,D$ 与 $A,C,B,D$ 都可行。右图中 $B\to C\to D\to B$ 要求 $B$ 排在自己之前，因此即使能先排出 $A$，也不存在完整的拓扑序。能否排出所有顶点，恰好可以用来判断依赖关系中是否存在有向环。无有向环的有向图称为**有向无环图**（DAG）。

### Kahn 算法

#### 算法思想

如果下一项活动还有未完成的先决条件，就不能选它。Kahn 算法为每个顶点维护它在**剩余图**中的入度：先统计全图入度，把所有入度为 $0$ 的顶点加入候选集合；每次取出一个候选 $u$，将它输出，再把每条 $u\to v$ 对应的剩余入度减 $1$。减到 $0$ 的 $v$ 才能加入候选集合。这相当于删去 $u$ 及其所有出边，却不必修改原图。

![八顶点依赖图，双圈标出初始候选 a 和 b](images/graph-dag-topological.svg)

图中 $g$ 有 $a,b,d$ 三个前驱。即使 $a,b$ 已输出，只要 $d$ 没输出，$g$ 的剩余入度仍是 $1$。若候选按先进先出处理，以顶点字母顺序选取初始候选：

| 本轮输出 | 未输出顶点的剩余入度（顶点:入度） | 队列（队头在左） |
| --- | --- | --- |
| — | a:0 b:0 c:1 d:1 e:2 f:2 g:3 h:1 | a, b |
| a | b:0 c:0 d:1 e:2 f:2 g:2 h:1 | b, c |
| b | c:0 d:1 e:2 f:2 g:1 h:0 | c, h |
| c | d:0 e:2 f:2 g:1 h:0 | h, d |
| h | d:0 e:2 f:1 g:1 | d |
| d | e:1 f:1 g:0 | g |
| g | e:1 f:0 | f |
| f | e:0 | e |
| e | — | 空 |

队列得到 $a,b,c,h,d,g,f,e$；改用栈，初始先压 $a$ 再压 $b$，得到 $b,h,a,c,d,g,f,e$。两种容器的区别只是**有多个合格候选时选谁**。若某轮有两个候选，它们之间没有未消解的先后约束；对 DAG 任选其一都能继续排完，因此拓扑序不唯一。反过来，若每轮都只有一个候选，整个序列由依赖关系唯一决定。

为什么候选为空时可以判断有环？若剩余图非空且每个顶点都还有前驱，从任一剩余顶点沿入边反复找前驱，总会重复某个顶点，得到有向环。反过来，环上的顶点始终要等环上另一个顶点被输出；没有第一个能进入候选集合的环上顶点。因而算法恰好在输出数等于顶点数时成功。未输出的顶点不一定都在环上：例如在 $B\to C\to B$ 之外再接一条 $C\to D$，$D$ 也无法被输出。

#### 接口约定

`graph_topological_kahn` 接收构建成功的 `GraphList`、候选容器种类及调用者提供的 `order` 数组（至少容纳 `vertex_count` 项）。返回 `true` 时，数组中依次存放完整拓扑序；无向图或含有向环时返回 `false`，不保证输出数组内容。空有向图的拓扑序为空；孤立顶点也必须进入拓扑序。算法不修改图，不使用边权，不分配堆内存。

#### 代码实现

```c
typedef enum
{
    GRAPH_TOPO_QUEUE,
    GRAPH_TOPO_STACK
} GraphTopoFrontier;

bool graph_topological_kahn(const GraphList *graph, GraphTopoFrontier frontier, int order[])
{
    if (!graph->directed)
    {
        return false;
    }

    int indegree[GRAPH_CAPACITY] = {0};
    int pending[GRAPH_CAPACITY];
    int n = graph->vertex_count;

    for (int u = 0; u < n; ++u)
    {
        for (int i = graph->first[u]; i != -1; i = graph->arcs[i].next)
        {
            ++indegree[graph->arcs[i].to];
        }
    }

    int front = 0;
    int end = 0;
    for (int u = 0; u < n; ++u)
    {
        if (indegree[u] == 0)
        {
            pending[end++] = u;
        }
    }

    int count = 0;
    while (front < end)
    {
        int u = frontier == GRAPH_TOPO_STACK ? pending[--end] : pending[front++];
        order[count++] = u;
        for (int i = graph->first[u]; i != -1; i = graph->arcs[i].next)
        {
            int v = graph->arcs[i].to;
            if (--indegree[v] == 0)
            {
                pending[end++] = v;
            }
        }
    }
    return count == n;
}
```

每个顶点只可能成为候选一次，所以线性队列无需回绕。栈模式中 `front` 始终为 $0$，`end` 是栈内元素数；队列模式中 `[front, end)` 是还未取出的区间。两种模式都只在末端加入候选。

#### 复杂度分析

用邻接表先扫一遍所有出边统计入度，再扫描每个已输出顶点的出边；每个顶点至多进出候选容器一次。时间为 $\Theta(|V|+|E|)$，除输出外的辅助空间为 $O(|V|)$。

换成邻接矩阵时，初始化要扫描整个有效矩阵：每遇到一个 `weight[u][v] != GRAPH_INF`，就累加入度 `indegree[v]`。输出 $u$ 后扫描矩阵第 $u$ 行更新入度。这里不能用权值是否非零判断弧是否存在，权值为 $0$ 的边仍然是一条依赖。总时间为 $\Theta(|V|^2)$，辅助空间仍为 $O(|V|)$（不计矩阵本身）。

### DFS 的逆完成序

#### 算法思想

拓扑排序也可以从另一端构造：沿出边深搜，一个顶点能在其所有后继处理完后再结束。注意这里用的是**退出递归**的顺序，而不是发现顺序。仍用上图，从 $a$ 出发，先走 $a\to c\to d$；在 $d$ 处先考察 $e$，再考察 $g$。随后从尚未访问的 $b$ 开始第二棵 DFS 树。

| 阶段 | 该阶段的发现顺序 | 该阶段的完成顺序 |
| --- | --- | --- |
| 从 $a$ 开始 | a, c, d, e, g, f | e, f, g, d, c, a |
| 再从 $b$ 开始 | b, h | h, b |

直接使用发现顺序会把 $g$ 排在 $b$ 前，违反 $b\to g$。把完整的完成序倒过来得到 $b,h,a,c,d,g,f,e$；它恰好与本例的栈版 Kahn 算法相同，但一般不必相同。

只有一个 `visited` 标记，无法区分指向正在递归的祖先和指向已经退出递归的顶点。检查每条边 $u\to v$ 时，要区分 $v$ 的三种状态：

| $v$ 的状态 | 含义 | 如何处理这条边 |
| --- | --- | --- |
| 未访问 | 尚未进入 DFS | 递归访问 $v$，使 $v$ 先于 $u$ 完成 |
| 访问中 | 递归尚未退出，$v$ 在当前调用链上 | 已有调用路径 $v\leadsto u$，再接 $u\to v$ 得到环 |
| 已完成 | 已退出递归 | $v$ 已经先于 $u$ 完成；继续检查其他出边 |

如果没有环，每条边的终点都比起点先完成，所以将完成序反转后，每条边都从前指向后。若有环，环上第一个被发现的顶点在退出前会沿深搜到达一条指回当前调用链的边；因此遇到「访问中」也是判环所需的检查，而不是仅用于改变输出顺序。

#### 接口约定

`graph_topological_dfs` 与 Kahn 算法使用相同的图和输出约定；从编号小到大的未访问顶点启动 DFS，沿邻接表的顺序检查出边。发生失败后，已经写入的部分结果不是完整拓扑序。

#### 代码实现

```c
typedef enum
{
    TOPO_UNSEEN,
    TOPO_ACTIVE,
    TOPO_FINISHED
} TopoVisit;

static bool graph_topo_visit(const GraphList *graph, int u, TopoVisit state[], int order[],
                             int *next)
{
    state[u] = TOPO_ACTIVE;
    for (int i = graph->first[u]; i != -1; i = graph->arcs[i].next)
    {
        int v = graph->arcs[i].to;
        if (state[v] == TOPO_ACTIVE)
        {
            return false;
        }
        if (state[v] == TOPO_UNSEEN && !graph_topo_visit(graph, v, state, order, next))
        {
            return false;
        }
    }
    state[u] = TOPO_FINISHED;
    order[--*next] = u;
    return true;
}

bool graph_topological_dfs(const GraphList *graph, int order[])
{
    if (!graph->directed)
    {
        return false;
    }

    TopoVisit state[GRAPH_CAPACITY] = {TOPO_UNSEEN};
    int next = graph->vertex_count;
    for (int u = 0; u < graph->vertex_count; ++u)
    {
        if (state[u] == TOPO_UNSEEN && !graph_topo_visit(graph, u, state, order, &next))
        {
            return false;
        }
    }
    return true;
}
```

完成一个顶点时直接从数组尾部向前写，不需要先存完成序再反转。外层循环不能省略：从单个起点出发可能访问不到其他顶点，更可能漏掉另一部分图中的环。

#### 复杂度分析

用邻接表，在无环图中各顶点进入 DFS 一次，各边检查一次，时间为 $\Theta(|V|+|E|)$；遇到环可以提前退出。状态数组为 $O(|V|)$ 空间，递归深度最坏为 $|V|$（例如一条有向链），总辅助空间为 $O(|V|)$。换成邻接矩阵时，每次处理一个顶点都要逐列扫描相应行，在无环图中共花 $\Theta(|V|^2)$ 时间。

### 选读：缩点与分量间的排序

前面两种拓扑排序都要求整张图没有有向环。图中有环时，能不能先把循环依赖「打包」起来，只在包与包之间排先后？这一小节初读可以跳过。

![强连通分量及其缩点结果](images/condensation.svg)

左图中，从 $0$ 能到达所有顶点，但 $2$ 无法返回 $0$，所以有两个强连通分量：$\{0,1\}$ 和 $\{2\}$。如果忽略边的方向，就只有一个连通分量。这样得到的连通分量称为**弱连通分量**。

右图把每个强连通分量合并成一个顶点，只保留分量之间的弧，这一操作称为**缩点**。如果缩点后还有有向环，沿环上的弧就能走到其他分量；在每个分量内部，任意两点又都互相可达，所以可以从进入分量的顶点走到离开分量的顶点。这样，环上的所有顶点就能互相到达，原本就应该属于同一个强连通分量。因此缩点后的图没有有向环，可以对**分量之间**做拓扑排序，但分量内部的循环依赖并没有消除。

## 关键路径

### AOE 网：事件发生与活动开始

排出依赖顺序后，还不知道工程何时能结束。以装修厨房为例：拆除旧厨房花 $2$ 天；随后可以同时开始现场施工和橱柜定制。现场施工依次经过水电、贴砖、刷墙，分别花 $3,4,2$ 天；定制橱柜花 $15$ 天。安装橱柜必须等两个分支都结束，再花 $2$ 天，最后安装台面花 $1$ 天。不考虑人员、设备等共享资源限制，施工线的路径长度为 $2+3+4+2+1=14$ 天，定制线的路径长度为 $2+15+2+1=20$ 天。不能在第 $14$ 天完成，因为安装橱柜要等到第 $17$ 天才能开始；也不必将两条支线的耗时相加，因为它们可以并行。

**AOE 网**（Activity on Edge）是以顶点表示事件、以有向边表示活动的带权 DAG。事件是里程碑，本身不耗时；活动 $u\to v$ 最早在事件 $u$ 发生后开始，其持续时间是边权 $w(u,v)$。所有进入 $v$ 的活动都结束后，事件 $v$ 才能发生。

| 容易混淆的地方 | AOV 网 | AOE 网 |
| --- | --- | --- |
| 顶点 | 活动，如「安装橱柜」 | 事件，如「可以安装橱柜」 |
| 有向边 | 活动之间的先后约束 | 具有持续时间的活动 |
| 典型问题 | 依赖是否可行，活动可按什么顺序安排？ | 工程最早何时完工，哪些活动不能延误？ |

只有一个入度为 $0$ 的**源点** $s$ 和一个出度为 $0$ 的**汇点** $t$ 时，两者分别表示整个工程的开始和结束。若原图有多个源点或汇点，就把它理解为一个允许各源点从时刻 $0$ 开始、必须等所有汇点完成的工程。等价地，可以加一个虚拟源点，以耗时 $0$ 的边连向每个原源点；再从每个原汇点连一条耗时 $0$ 的边到虚拟汇点。虚拟边只表达依赖，不是实际活动。这样，即使有互不相连的分支，也有一个统一的完工时刻。

### 事件时间与活动余量

#### 算法思想

假设两项前置活动分别在时刻 $5$ 和 $6$ 完成，汇合事件最早只能在时刻 $6$ 发生。沿拓扑序正推，每条出边都给弧头的最早时间提供一个下界；等所有前驱处理结束，再取最大的下界。令 $V_e(v)$ 为事件 $v$ 的**最早发生时间**：

$$
V_e(s)=0,\qquad V_e(v)=\max_{u\to v}\bigl(V_e(u)+w(u,v)\bigr).
$$

因此 $V_e(v)$ 等于从源点到 $v$ 的最长路径长度，长度是边权之和，而不是边数。任何日程都不能早于这个下界；若各活动在其弧尾事件最早发生时就开始，又能同时实现所有下界。由此，最短工期 $T=V_e(t)$ 反而由**最长**的源汇路径决定，这样的路径称为**关键路径**。在有多个原汇点的图中，$T$ 就是各原汇点最早发生时间的最大值。

反过来，假设事件 $u$ 之后有两个活动：一个耗时 $2$、必须在时刻 $8$ 完成；另一个耗时 $3$、必须在时刻 $10$ 完成。两个要求分别是 $u$ 不晚于时刻 $6$ 和 $7$，所以最多只能等到时刻 $6$。沿逆拓扑序反推，取所有后继限制中最紧的那个。令 $V_l(v)$ 为不推迟工期的**最迟发生时间**：

$$
V_l(t)=T,\qquad V_l(u)=\min_{u\to v}\bigl(V_l(v)-w(u,v)\bigr).
$$

有多个原汇点时，每个原汇点的最迟发生时间都初始化为同一个 $T$，不是分别初始化为各自的 $V_e$；提前完成的支线可以在完工前等待。实现时只需令所有源点的 $V_e$ 为 $0$、各汇点的 $V_l$ 为 $T$，不必真的存入虚拟顶点和虚拟边。

事件并不是活动。某条活动的最早开始时间由弧尾决定；要使该活动及时完成，最迟开始时间则由弧头倒扣其持续时间。对边 $a=(u,v)$，

$$
e(a)=V_e(u),\qquad l(a)=V_l(v)-w(u,v),\qquad \operatorname{slack}(a)=l(a)-e(a).
$$

$\operatorname{slack}(a)$（**总时差**，也称时间余量）是活动 $a$ 相对其最早开始时间可推迟的上限，允许在不延期的前提下相应调整后续活动。不同活动的余量不是可以各自独立消耗的预算。例如一条支线有两个连续活动，各耗时 $2$，另一条并行线耗时 $5$；前一条支线两项活动的总时差都是 $1$，却不能各自额外拖延 $1$ 而仍在时刻 $5$ 完工。

![六事件 AOE 网，粗箭头标出关键路径](images/graph-dag-critical.svg)

以图中的 $v_4$ 为例：来自 $v_2$ 的活动最早在 $3+2=5$ 完成，来自 $v_3$ 的活动最早在 $2+4=6$ 完成，因此 $V_e(v_4)=6$。再看反推的 $v_3$：走 $v_4$ 要留 $4$，走 $v_6$ 要留 $3$，故 $V_l(v_3)=\min(6-4,8-3)=2$。完整事件时间如下：

| 事件 | $v_1$ | $v_2$ | $v_3$ | $v_4$ | $v_5$ | $v_6$ |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| $V_e$ | 0 | 3 | 2 | 6 | 6 | 8 |
| $V_l$ | 0 | 4 | 2 | 6 | 7 | 8 |

| 活动 | $a_1$ | $a_2$ | $a_3$ | $a_4$ | $a_5$ | $a_6$ | $a_7$ | $a_8$ |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| $e$ | 0 | 0 | 3 | 3 | 2 | 2 | 6 | 6 |
| $l$ | 1 | 0 | 4 | 4 | 2 | 5 | 6 | 7 |
| $l-e$ | 1 | 0 | 1 | 1 | 0 | 3 | 0 | 1 |

时间余量为 $0$ 的活动称为**关键活动**：图中的 $a_2,a_5,a_7$ 串成关键路径 $v_1\to v_3\to v_4\to v_6$，总工期为 $8$。这里容易误判的是 $a_6$：它的两个端点都有 $V_e=V_l$，即都是**关键事件**，但 $a_6$ 本身并不关键，因为从 $v_3$ 直达 $v_6$ 只要 $3$，还剩 $3$ 的余量。判断活动必须检验边的总时差，而不能只看端点：若边的总时差为 $0$，到其弧尾的最长前缀、这条边、从其弧头到汇点的最长后缀拼起来恰好长 $T$，它才位于某条关键路径上；若余量为正，任何经过该边的路径都比 $T$ 短。

**关键路径可以有多条。** 例如 $s\to a\to t$ 上两个活动耗时 $2,3$，$s\to b\to t$ 上两个活动耗时 $4,1$，两条路径都长 $5$，四条边都关键。只将 $s\to a$ 缩短 $1$，工程仍要等另一条路径上的工作做完。要缩短工期，必须让每一条原关键路径都变短；若某个活动为多条路径共有，缩短它可以同时影响这些路径。改变持续时间后，原先较短的路径也可能成为新的关键路径，应重新计算。

#### 接口约定

- `graph_critical_schedule` 接收构建成功的 `GraphList` 及调用者提供的 `GraphSchedule` 输出对象。若图不是非空有向无环图，或存在负持续时间，则返回 `false`，不改写输出对象。允许持续时间为 $0$；只有一个事件且没有活动时工期为 $0$。路径至多经过 `GRAPH_CAPACITY - 1` 条边，累计时间使用 `int64_t`。
- 若有多个源点或汇点，按前述统一开始、统一结束的模型计算，不改变原图或顶点编号；结果只包含原图事件。成功时，`earliest` 和 `latest` 的有效区间均为 `[0, vertex_count)`，`duration` 是整个工程最短工期。
- `graph_activity_times` 接收成功求得的日程、活动的弧尾下标和该弧尾邻接表中的一条弧，返回其开始时间与总时差。调用者应确保三者对应同一次构图及计算；扫描出边时，弧尾就是当前顶点。`slack == 0` 即可识别关键活动。

#### 代码实现

下面的实现不实际添加虚拟源点、虚拟汇点或虚拟边，而是用初值和取最大值的操作表达同样的约束。正推前，所有顶点的最早发生时间都置为 $0$；源点没有入边，因此保留这个初值。正推时，取各汇点（没有出边的顶点）的最早发生时间的最大值作为工期 $T$。逆推时，每个顶点的最迟发生时间都从 $T$ 开始，再根据后继的限制取更小的值。汇点没有后继，因而保留共同的截止时刻 $T$。

```c
typedef struct
{
    int64_t earliest[GRAPH_CAPACITY];
    int64_t latest[GRAPH_CAPACITY];
    int64_t duration;
} GraphSchedule;

typedef struct
{
    int64_t earliest_start;
    int64_t latest_start;
    int64_t slack;
} GraphActivityTimes;

bool graph_critical_schedule(const GraphList *graph, GraphSchedule *schedule)
{
    int n = graph->vertex_count;
    int order[GRAPH_CAPACITY];
    if (n == 0 || !graph_topological_kahn(graph, GRAPH_TOPO_QUEUE, order))
    {
        return false;
    }

    int64_t earliest[GRAPH_CAPACITY] = {0};
    int64_t duration = 0;
    for (int k = 0; k < n; ++k)
    {
        int u = order[k];
        if (graph->first[u] == -1 && earliest[u] > duration)
        {
            duration = earliest[u];
        }

        for (int i = graph->first[u]; i != -1; i = graph->arcs[i].next)
        {
            const GraphArc *arc = &graph->arcs[i];
            if (arc->weight < 0)
            {
                return false;
            }
            int64_t finish = earliest[u] + arc->weight;
            if (finish > earliest[arc->to])
            {
                earliest[arc->to] = finish;
            }
        }
    }

    schedule->duration = duration;
    for (int k = n; k > 0; --k)
    {
        int u = order[k - 1];
        int64_t latest = duration;
        for (int i = graph->first[u]; i != -1; i = graph->arcs[i].next)
        {
            const GraphArc *arc = &graph->arcs[i];
            int64_t start = schedule->latest[arc->to] - arc->weight;
            if (start < latest)
            {
                latest = start;
            }
        }
        schedule->earliest[u] = earliest[u];
        schedule->latest[u] = latest;
    }
    return true;
}

GraphActivityTimes graph_activity_times(const GraphSchedule *schedule, int from,
                                        const GraphArc *arc)
{
    int64_t earliest = schedule->earliest[from];
    int64_t latest = schedule->latest[arc->to] - arc->weight;
    return (GraphActivityTimes){earliest, latest, latest - earliest};
}
```

逆推时，所有后继的最迟时间都已写入；以 `duration` 为最迟时间的初值，对没有后继的顶点正好保留统一的截止时刻。持续时间非负，逆推所得的事件时间不会大于工期，也不会小于已经可行的最早时间。特别地，对每条边 $u\to v$，$V_l(v)\ge V_e(v)\ge V_e(u)+w(u,v)$，所以计算最迟开始时间时不会减出负值。

#### 复杂度分析

拓扑排序、正推、反推各用 $O(|V|+|E|)$ 时间，总时间为 $\Theta(|V|+|E|)$（成功时）；除结果外的辅助空间为 $O(|V|)$。查询一条已经定位到的活动耗时 $\Theta(1)$；若只给两个端点，定位该弧须查找弧尾的出边表。用邻接矩阵时，正、逆两遍都沿各行扫描存在的边，时间为 $\Theta(|V|^2)$。

若只求一条关键路径，可从归一化后的源点起，反复选取总时差为 $0$ 的出边，直至汇点；若要枚举所有关键路径，就遍历由关键活动组成的子图中的所有源汇路径。多源多汇而未实际添加虚拟边时，起点取最迟时间为 $0$ 的原源点，终点取最早时间等于 $T$ 的原汇点。计算关键活动不要求枚举路径：每经过一个可以二选一、随后汇合的分支，路径数就可能翻倍，全部路径的输出量可能随图的规模指数增长。

### 思考题：工程工期与调整

**题目。** 在下图的 AOE 网中，求最短工期及关键活动。以最短工期完成工程时，哪些活动可能与 $e$ 同时进行一段正长度的时间？哪个活动余量最大？若 $b$ 在时刻 $6$ 开始，工期不变时它最多能持续多久？若 $b$ 的持续时间不能改变，压缩哪个活动可以保持原工期？

![工程调整练习，边标注活动名称与持续时间](images/graph-dag-exercise.svg)

**思路。** 先找源点 $1$ 与汇点 $5$，再沿 $1,3,4,2,6,7,5$ 正推。从 $4$ 到 $7$ 虽只有一条边，却比经过 $6$ 的路径耗时更长：$V_e(7)=\max(5+4,6+1)=9$。继续得到 $V_e(5)=12$，关键路径是 $a,e,m,n$。$e$ 必须在时刻 $2$ 开始、时刻 $5$ 结束；最早日程下，$b$、$c$ 和 $d$ 都与这段时间重叠，其他活动不是在 $e$ 开始前结束，就是必须等 $e$ 完成后才能开始。

从 $5$ 的截止时刻 $12$ 反推得到各事件的最迟时间，再逐边计算余量。$j$ 最早在 $5$ 开始，最迟在 $12-1=11$ 开始，余量 $6$ 为全图最大。若 $b$ 到时刻 $6$ 才开始，沿它之后的活动 $k$ 还需 $2$，因此 $b$ 的持续时间最多为 $12-6-2=4$。若仍需 $5$，可将 $k$ 从 $2$ 压缩到 $1$；$b$ 到时刻 $11$ 完成，$k$ 仍可在 $12$ 完成，原关键路径不受影响。整道题只需两遍拓扑递推与逐边检查，无须枚举路径。

## 思考题

### 一、固定边数，怎样保留尽可能多的连通分量？

**题目。** 一个简单无向图有 $51$ 个顶点、$21$ 条边。最多能有多少个连通分量？

**思路。** 先看一个小例子：一个简单无向图有 $5$ 个顶点、$3$ 条边，最多能有几个连通分量？从 $5$ 个孤立顶点 $A,B,C,D,E$ 开始，先加边 $AB$ 和 $BC$，得到分量 $\{A,B,C\}$、$\{D\}$ 和 $\{E\}$。第三条边若选 $CD$，就只剩 $2$ 个分量；若选 $AC$，则仍有 $3$ 个分量。可见，只有边的两个端点分属不同分量，加入这条边才会合并分量，使分量数减少 $1$。

既然分量内部可以加边而不减少分量数，能不能把边尽量集中到少数顶点上？从孤立顶点开始，形成一个含 $s$ 个顶点的分量，需要把这 $s$ 个单顶点分量并成一个，因此恰好消耗 $s-1$ 次合并。分量内每对不同的顶点之间至多有一条边，所以最多容纳 $\binom{s}{2}$ 条边。

设两个分量分别消耗 $a$ 次和 $b$ 次合并。若把这 $a+b$ 次合并集中用在一个分量上，就能得到一个含 $a+b+1$ 个顶点的分量，原先两个分量中的其余一个顶点则单独保留。总顶点数和分量数都不变，能容纳的边数却增加了 $ab$：

$$
\binom{a+b+1}{2}-\binom{a+1}{2}-\binom{b+1}{2}=ab.
$$

第一项是集中后一个大分量的边数上限，孤立顶点不容纳任何边；后两项分别是集中前两个分量的边数上限。因为 $ab\ge 0$，反复集中合并次数不会降低边数上限。

因此，相比全是孤立顶点的初始状态，减少 $k$ 个分量时最多容纳 $\binom{k+1}{2}$ 条边：$k$ 次合并最多把 $k+1$ 个顶点并成一个分量，把这个分量建成完全图便达到上限。回到小例子，只合并一次最多放一条边；合并两次便可用三角形放下三条边。因此，$5$ 个顶点、$3$ 条边时最多有 $3$ 个分量。

回到原题，$k=5$ 时边数上限是 $\binom{6}{2}=15$，不足以放下 $21$ 条边；$k=6$ 时可以把 $21$ 条边全放进 $7$ 个顶点的完全图。其余 $44$ 个顶点保持孤立，加上完全图所在的分量，最多共有 $45$ 个连通分量。

一般地，给定 $n$ 个顶点和 $m$ 条边，在 $0$ 到 $n-1$ 之间二分查找使 $\binom{k+1}{2}\ge m$ 成立的最小 $k$，答案就是 $n-k$。当 $m=0$ 时无需合并；当 $m>0$ 时，先用 $k$ 条边把 $k+1$ 个顶点连成一棵树，再补边至 $m$ 条即可，因为 $k\le m\le\binom{k+1}{2}$。

只计算最多能有几个分量，无须实际构图。二分查找的时间为 $O(\log n)$，额外空间为 $O(1)$；上述边数上限只适用于没有重边和自环的无向图。

### 二、怎样判断一个拓扑序是否唯一？

**题目。** 给定一个 DAG，不枚举所有拓扑序，判断它是否只有一种合法顺序。

**思路。** 在删除零入度顶点时，如果眼前有两个候选，能不能交换先后？例如 $0\to2$、$1\to2$ 的初始候选是 $0$ 和 $1$；任选其一后，另一个仍是零入度，二者各自都能作为合法序列的下一项，因此不唯一。反过来，若每轮只有一个候选，下一项每次都被强制确定；单顶点图就是边界例。把候选数量的检查放进 Kahn 算法即可，邻接表下时间 $\Theta(n+m)$、额外空间 $\Theta(n)$。若输入可能有环，还应完成排序并检查是否输出全部顶点，不能把「不存在拓扑序」判成「唯一」。
