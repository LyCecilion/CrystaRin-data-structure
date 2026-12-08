#include <assert.h>

static void test_graph_builders(void)
{
    const GraphEdge directed[] = {{0, 1, 0}, {0, 2, -2}, {2, 1, 7}, {1, 0, 4}};
    GraphMatrix matrix;
    GraphList list;
    GraphCrossList cross;
    GraphMultiList multi;
    assert(graph_matrix_build(&matrix, 4, true, directed, 4));
    assert(graph_list_build(&list, 4, true, directed, 4));
    assert(graph_cross_build(&cross, 4, directed, 4));
    assert(matrix.weight[0][1] == 0 && matrix.weight[1][0] == 4);
    assert(matrix.weight[0][2] == -2 && matrix.weight[2][0] == GRAPH_INF);
    assert(matrix.weight[0][0] == GRAPH_INF);
    int first = list.first[0];
    int next = list.arcs[first].next;
    assert(list.arcs[first].to == 1 && list.arcs[first].weight == 0);
    assert(list.arcs[next].to == 2 && list.arcs[next].next == -1);
    assert(list.first[3] == -1);
    assert(cross.first_out[0] == cross.first_in[1]);
    first = cross.first_out[0];
    assert(cross.arcs[cross.arcs[first].next_out].edge.to == 2);
    assert(cross.arcs[cross.arcs[first].next_in].edge.from == 2);
    assert(cross.first_in[3] == -1 && cross.first_out[3] == -1);

    const GraphEdge undirected[] = {{0, 1, 0}, {0, 2, 2}, {1, 2, 3}, {1, 3, 6}};
    assert(graph_multi_build(&multi, 4, undirected, 4));
    assert(multi.first[0] == multi.first[1]);
    first = multi.first[1];
    int via_zero = graph_multi_next(&multi, 0, first);
    int via_one = graph_multi_next(&multi, 1, first);
    assert(via_zero != via_one && multi.edges[via_zero].edge.from == 0);
    assert(multi.edges[via_one].edge.from == 1 && multi.edges[via_one].edge.to == 2);
    next = graph_multi_next(&multi, 1, via_one);
    assert(next == multi.first[3] && graph_multi_next(&multi, 3, next) == -1);

    const GraphEdge reversed[] = {{0, 1, 0}, {1, 0, 1}};
    const GraphEdge repeated[] = {{0, 2, 9}, {0, 2, 1}};
    const GraphEdge invalid[] = {{0, 1, 5}, {3, 3, 4}};
    const GraphEdge out_of_range[] = {{-1, 0, 1}};
    assert(!graph_matrix_build(&matrix, 4, false, reversed, 2));
    assert(matrix.directed && matrix.weight[0][2] == -2);
    assert(!graph_list_build(&list, 4, true, invalid, 2));
    assert(list.arcs[list.first[0]].weight == 0);
    assert(!graph_cross_build(&cross, 4, repeated, 2));
    assert(cross.arcs[cross.first_out[0]].edge.to == 1);
    assert(!graph_multi_build(&multi, 4, out_of_range, 1));
    assert(multi.edges[multi.first[3]].edge.weight == 6);
    assert(!graph_list_build(&list, GRAPH_CAPACITY + 1, true, NULL, 0));
    assert(!graph_list_build(&list, 1, true, undirected, 1));

    GraphEdge complete[GRAPH_ARC_CAPACITY];
    int length = 0;
    for (int i = 0; i < GRAPH_CAPACITY; ++i)
    {
        for (int j = 0; j < GRAPH_CAPACITY; ++j)
        {
            if (i != j)
            {
                complete[length++] = (GraphEdge){i, j, 1};
            }
        }
    }
    assert(graph_list_build(&list, GRAPH_CAPACITY, true, complete, length));
    int count = 0;
    for (int i = list.first[GRAPH_CAPACITY - 1]; i != -1; i = list.arcs[i].next)
    {
        assert(list.arcs[i].to == count++);
    }
    assert(count == GRAPH_CAPACITY - 1);
}

static void assert_graph_walk(const GraphWalk *walk, const int *order, const int *parent,
                              int length)
{
    assert(walk->length == length);
    for (int i = 0; i < length; ++i)
    {
        assert(walk->order[i] == order[i]);
        assert(walk->parent[i] == parent[i]);
    }
}

static void test_graph_walks(void)
{
    const GraphEdge edges[] = {{0, 1, 0}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}, {3, 4, -1}};
    const int dfs_order[] = {0, 1, 3, 2, 4, 5};
    const int dfs_parent[] = {-1, 0, 3, 1, 3, -1};
    const int bfs_order[] = {0, 1, 2, 3, 4, 5};
    const int bfs_parent[] = {-1, 0, 0, 1, 3, -1};
    GraphList list;
    GraphMatrix matrix;
    GraphWalk walk;
    assert(graph_matrix_build(&matrix, 6, false, edges, 5));
    assert(graph_list_build(&list, 6, false, edges, 5));
    graph_matrix_dfs(&matrix, &walk);
    assert_graph_walk(&walk, dfs_order, dfs_parent, 6);
    graph_list_dfs(&list, &walk);
    assert_graph_walk(&walk, dfs_order, dfs_parent, 6);
    graph_matrix_bfs(&matrix, &walk);
    assert_graph_walk(&walk, bfs_order, bfs_parent, 6);
    graph_list_bfs(&list, &walk);
    assert_graph_walk(&walk, bfs_order, bfs_parent, 6);

    const GraphEdge directed[] = {{0, 2, 0}, {0, 1, 1}, {3, 0, 1}};
    const int list_order[] = {0, 2, 1, 3};
    const int matrix_order[] = {0, 1, 2, 3};
    const int roots[] = {-1, 0, 0, -1};
    assert(graph_matrix_build(&matrix, 4, true, directed, 3));
    assert(graph_list_build(&list, 4, true, directed, 3));
    graph_matrix_dfs(&matrix, &walk);
    assert_graph_walk(&walk, matrix_order, roots, 4);
    graph_list_bfs(&list, &walk);
    assert_graph_walk(&walk, list_order, roots, 4);

    assert(graph_matrix_build(&matrix, 0, false, NULL, 0));
    assert(graph_list_build(&list, 0, true, NULL, 0));
    graph_matrix_bfs(&matrix, &walk);
    assert(walk.length == 0);
    graph_list_dfs(&list, &walk);
    assert(walk.length == 0);
}

static void assert_mst_forest(const GraphMatrix *graph, const GraphSpanningForest *forest,
                              int component_count, int64_t total_weight)
{
    int vertex_count = graph->vertex_count;
    assert(forest->component_count == component_count);
    assert(forest->edge_count == vertex_count - component_count);
    assert(forest->total_weight == total_weight);

    int component[GRAPH_CAPACITY];
    for (int v = 0; v < vertex_count; ++v)
    {
        component[v] = v;
    }
    int64_t sum = 0;
    for (int i = 0; i < forest->edge_count; ++i)
    {
        GraphEdge edge = forest->edges[i];
        assert(edge.from >= 0 && edge.from < vertex_count);
        assert(edge.to >= 0 && edge.to < vertex_count);
        assert(graph->weight[edge.from][edge.to] == edge.weight);
        sum += edge.weight;

        int from_component = component[edge.from];
        int to_component = component[edge.to];
        assert(from_component != to_component);
        for (int v = 0; v < vertex_count; ++v)
        {
            if (component[v] == to_component)
            {
                component[v] = from_component;
            }
        }
    }
    assert(sum == total_weight);
    for (int u = 0; u < vertex_count; ++u)
    {
        for (int v = u + 1; v < vertex_count; ++v)
        {
            if (graph->weight[u][v] != GRAPH_INF)
            {
                assert(component[u] == component[v]);
            }
        }
    }
}

static void check_mst_case(int vertex_count, const GraphEdge *edges, int edge_count,
                           int component_count, int64_t total_weight)
{
    GraphMatrix graph;
    assert(graph_matrix_build(&graph, vertex_count, false, edges, edge_count));
    GraphSpanningForest forest;
    graph_prim_forest(&graph, &forest);
    assert_mst_forest(&graph, &forest, component_count, total_weight);
    graph_kruskal_forest_sorted(vertex_count, edges, edge_count, &forest);
    assert_mst_forest(&graph, &forest, component_count, total_weight);
}

static void test_mst(void)
{
    static const GraphEdge prim_example[] = {{2, 4, 2},  {0, 2, 3},  {1, 2, 5},
                                             {1, 4, 6},  {3, 4, 7},  {1, 3, 8},
                                             {0, 1, 10}, {3, 5, 11}, {4, 5, 17}};
    check_mst_case(6, prim_example, 9, 1, 28);

    static const GraphEdge first_tie[] = {{1, 2, 5},  {1, 3, 6},  {2, 3, 6},  {0, 5, 10},
                                          {1, 5, 11}, {3, 5, 14}, {3, 4, 18}, {0, 4, 19},
                                          {0, 1, 21}, {4, 5, 33}};
    static const GraphEdge second_tie[] = {{1, 2, 5},  {2, 3, 6},  {1, 3, 6},  {0, 5, 10},
                                           {1, 5, 11}, {3, 5, 14}, {3, 4, 18}, {0, 4, 19},
                                           {0, 1, 21}, {4, 5, 33}};
    check_mst_case(6, first_tie, 10, 1, 50);
    check_mst_case(6, second_tie, 10, 1, 50);

    GraphSpanningForest forest;
    graph_kruskal_forest_sorted(6, first_tie, 10, &forest);
    assert(forest.edges[1].from == 1 && forest.edges[1].to == 3);
    graph_kruskal_forest_sorted(6, second_tie, 10, &forest);
    assert(forest.edges[1].from == 2 && forest.edges[1].to == 3);

    static const GraphEdge fragmented[] = {{5, 6, INT32_MIN}, {4, 5, -5},        {6, 7, 0},
                                           {1, 2, INT32_MAX}, {2, 3, INT32_MAX}, {1, 3, INT32_MAX}};
    check_mst_case(9, fragmented, 6, 4, (int64_t)INT32_MAX * 2 + INT32_MIN - 5);

    static const GraphEdge large_total[] = {{0, 1, INT32_MAX}, {1, 2, INT32_MAX}};
    check_mst_case(3, large_total, 2, 1, (int64_t)INT32_MAX * 2);
    check_mst_case(3, NULL, 0, 3, 0);
    check_mst_case(0, NULL, 0, 0, 0);
}

static void test_shortest(void)
{
    GraphMatrix graph;
    GraphDijkstra dijkstra;
    GraphFloyd floyd;
    int path[GRAPH_CAPACITY];

    const GraphEdge dijkstra_example[] = {{0, 2, 10}, {0, 4, 30}, {0, 5, 100}, {1, 2, 5},
                                          {2, 3, 50}, {3, 5, 10}, {4, 3, 20},  {4, 5, 60}};
    assert(graph_matrix_build(&graph, 6, true, dijkstra_example, 8));
    assert(graph_dijkstra(&graph, 0, &dijkstra));
    const int64_t dijkstra_distance[] = {0, GRAPH_INF, 10, 50, 30, 60};
    for (int v = 0; v < 6; ++v)
    {
        assert(dijkstra.distance[v] == dijkstra_distance[v]);
    }
    assert(graph_dijkstra_path(&dijkstra, 5, path) == 4);
    assert(path[0] == 0 && path[1] == 4 && path[2] == 3 && path[3] == 5);
    assert(graph_dijkstra_path(&dijkstra, 1, path) == 0 && path[3] == 5);
    assert(graph_dijkstra_path(&dijkstra, 0, path) == 1 && path[0] == 0);
    assert(!graph_dijkstra(&graph, 6, &dijkstra));
    assert(dijkstra.source == 0 && dijkstra.distance[5] == 60);

    const GraphEdge floyd_example[] = {{0, 1, 4}, {0, 2, 11}, {1, 0, 6}, {1, 2, 2}, {2, 0, 3}};
    assert(graph_matrix_build(&graph, 3, true, floyd_example, 5));
    graph_floyd(&graph, &floyd);
    const int64_t floyd_distance[3][3] = {{0, 4, 6}, {5, 0, 2}, {3, 7, 0}};
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            assert(floyd.distance[i][j] == floyd_distance[i][j]);
        }
    }
    assert(graph_floyd_path(&floyd, 0, 2, path) == 3);
    assert(path[0] == 0 && path[1] == 1 && path[2] == 2);
    assert(graph_floyd_path(&floyd, 2, 1, path) == 3);
    assert(path[0] == 2 && path[1] == 0 && path[2] == 1);

    const GraphEdge zero_edges[] = {{0, 1, 0}, {1, 2, 0}, {2, 1, 0}, {2, 3, 4}};
    assert(graph_matrix_build(&graph, 4, true, zero_edges, 4));
    assert(graph_dijkstra(&graph, 0, &dijkstra));
    assert(dijkstra.distance[1] == 0 && dijkstra.distance[2] == 0 && dijkstra.distance[3] == 4);
    assert(graph_dijkstra_path(&dijkstra, 3, path) == 4);
    assert(path[0] == 0 && path[1] == 1 && path[2] == 2 && path[3] == 3);
    graph_floyd(&graph, &floyd);
    assert(floyd.distance[0][1] == 0 && floyd.distance[0][2] == 0 && floyd.distance[0][3] == 4);
    assert(graph_floyd_path(&floyd, 0, 3, path) == 4);
    assert(path[0] == 0 && path[1] == 1 && path[2] == 2 && path[3] == 3);

    const GraphEdge negative_example[] = {{0, 2, 5}, {0, 1, 2}, {0, 3, 8}, {1, 2, 2}, {3, 1, -7}};
    assert(graph_matrix_build(&graph, 4, true, negative_example, 5));
    assert(!graph_dijkstra(&graph, 2, &dijkstra));
    assert(dijkstra.source == 0 && dijkstra.distance[3] == 4);
    graph_floyd(&graph, &floyd);
    assert(floyd.distance[3][1] == -7 && floyd.distance[0][1] == 1 && floyd.distance[0][2] == 3);
    assert(graph_floyd_path(&floyd, 0, 2, path) == 4);
    assert(path[0] == 0 && path[1] == 3 && path[2] == 1 && path[3] == 2);

    const GraphEdge cycle[] = {{0, 1, 2}, {1, 2, -4}, {2, 1, 1}, {2, 3, 5}};
    assert(graph_matrix_build(&graph, 5, true, cycle, 4));
    graph_floyd(&graph, &floyd);
    const int64_t cycle_distance[5][5] = {
        {0, GRAPH_NEG_INF, GRAPH_NEG_INF, GRAPH_NEG_INF, GRAPH_INF},
        {GRAPH_INF, GRAPH_NEG_INF, GRAPH_NEG_INF, GRAPH_NEG_INF, GRAPH_INF},
        {GRAPH_INF, GRAPH_NEG_INF, GRAPH_NEG_INF, GRAPH_NEG_INF, GRAPH_INF},
        {GRAPH_INF, GRAPH_INF, GRAPH_INF, 0, GRAPH_INF},
        {GRAPH_INF, GRAPH_INF, GRAPH_INF, GRAPH_INF, 0},
    };
    for (int i = 0; i < 5; ++i)
    {
        for (int j = 0; j < 5; ++j)
        {
            assert(floyd.distance[i][j] == cycle_distance[i][j]);
            assert(floyd.predecessor[i][j] == -1);
        }
    }
    assert(graph_floyd_path(&floyd, 0, 0, path) == 1 && path[0] == 0);
    assert(graph_floyd_path(&floyd, 0, 4, path) == 0 && path[0] == 0);
    assert(graph_floyd_path(&floyd, 0, 3, path) == 0 && path[0] == 0);
    assert(graph_floyd_path(&floyd, 1, 1, path) == 0 && path[0] == 0);

    const GraphEdge undirected_negative[] = {{0, 1, -1}};
    assert(graph_matrix_build(&graph, 2, false, undirected_negative, 1));
    graph_floyd(&graph, &floyd);
    assert(floyd.distance[0][0] == GRAPH_NEG_INF && floyd.distance[1][0] == GRAPH_NEG_INF);

    const int last = GRAPH_CAPACITY - 1;
    GraphEdge chain[GRAPH_CAPACITY - 1];
    for (int i = 0; i < last; ++i)
    {
        chain[i] = (GraphEdge){i, i + 1, INT_MAX};
    }
    assert(graph_matrix_build(&graph, GRAPH_CAPACITY, true, chain, last));
    assert(graph_dijkstra(&graph, 0, &dijkstra));
    assert(dijkstra.distance[last] == (int64_t)last * INT_MAX);
    assert(graph_dijkstra_path(&dijkstra, last, path) == GRAPH_CAPACITY);
    for (int i = 0; i <= last; ++i)
    {
        assert(path[i] == i);
    }
    for (int i = 0; i < last; ++i)
    {
        chain[i].weight = INT_MIN;
    }
    assert(graph_matrix_build(&graph, GRAPH_CAPACITY, true, chain, last));
    graph_floyd(&graph, &floyd);
    assert(floyd.distance[0][last] == (int64_t)last * INT_MIN);
    assert(graph_floyd_path(&floyd, 0, last, path) == GRAPH_CAPACITY);
    for (int i = 0; i <= last; ++i)
    {
        assert(path[i] == i);
    }

    GraphEdge dense[GRAPH_ARC_CAPACITY];
    int edge_count = 0;
    for (int i = 0; i < GRAPH_CAPACITY; ++i)
    {
        for (int j = 0; j < GRAPH_CAPACITY; ++j)
        {
            if (i != j)
            {
                dense[edge_count++] = (GraphEdge){i, j, INT_MIN};
            }
        }
    }
    assert(graph_matrix_build(&graph, GRAPH_CAPACITY, true, dense, edge_count));
    graph_floyd(&graph, &floyd);
    for (int i = 0; i < GRAPH_CAPACITY; ++i)
    {
        for (int j = 0; j < GRAPH_CAPACITY; ++j)
        {
            assert(floyd.distance[i][j] == GRAPH_NEG_INF);
        }
    }
}

static void test_topological_orders(void)
{
    const GraphEdge edges[] = {
        {0, 2, 0}, {0, 6, 0}, {1, 6, 0}, {1, 7, 0}, {2, 3, 0},
        {3, 4, 0}, {3, 6, 0}, {6, 5, 0}, {7, 5, 0}, {5, 4, 0},
    };
    const int queue_order[] = {0, 1, 2, 7, 3, 6, 5, 4};
    const int stack_order[] = {1, 7, 0, 2, 3, 6, 5, 4};
    GraphList graph;
    int order[GRAPH_CAPACITY];

    assert(graph_list_build(&graph, 8, true, edges, sizeof edges / sizeof edges[0]));
    assert(graph_topological_kahn(&graph, GRAPH_TOPO_QUEUE, order));
    for (int i = 0; i < 8; ++i)
    {
        assert(order[i] == queue_order[i]);
    }
    assert(graph_topological_kahn(&graph, GRAPH_TOPO_STACK, order));
    for (int i = 0; i < 8; ++i)
    {
        assert(order[i] == stack_order[i]);
    }
    assert(graph_topological_dfs(&graph, order));
    for (int i = 0; i < 8; ++i)
    {
        assert(order[i] == stack_order[i]);
    }

    const GraphEdge cycle[] = {{0, 1, 0}, {2, 3, 0}, {3, 2, 0}, {3, 4, 0}};
    assert(graph_list_build(&graph, 5, true, cycle, sizeof cycle / sizeof cycle[0]));
    assert(!graph_topological_kahn(&graph, GRAPH_TOPO_QUEUE, order));
    assert(!graph_topological_kahn(&graph, GRAPH_TOPO_STACK, order));
    assert(!graph_topological_dfs(&graph, order));

    assert(graph_list_build(&graph, 2, false, edges, 0));
    assert(!graph_topological_kahn(&graph, GRAPH_TOPO_QUEUE, order));
    assert(!graph_topological_dfs(&graph, order));
}

static const GraphArc *test_dag_arc(const GraphList *graph, int from, int to)
{
    for (int i = graph->first[from]; i != -1; i = graph->arcs[i].next)
    {
        if (graph->arcs[i].to == to)
        {
            return &graph->arcs[i];
        }
    }
    return NULL;
}

static void test_schedule_course_example(void)
{
    const GraphEdge edges[] = {
        {0, 1, 3}, {0, 2, 2}, {1, 3, 2}, {1, 4, 3}, {2, 3, 4}, {2, 5, 3}, {3, 5, 2}, {4, 5, 1},
    };
    const int earliest[] = {0, 3, 2, 6, 6, 8};
    const int latest[] = {0, 4, 2, 6, 7, 8};
    const int earliest_start[] = {0, 0, 3, 3, 2, 2, 6, 6};
    const int latest_start[] = {1, 0, 4, 4, 2, 5, 6, 7};
    const int slack[] = {1, 0, 1, 1, 0, 3, 0, 1};
    GraphList graph;
    GraphSchedule schedule;
    assert(graph_list_build(&graph, 6, true, edges, sizeof edges / sizeof edges[0]));
    assert(graph_critical_schedule(&graph, &schedule));
    assert(schedule.duration == 8);
    for (int v = 0; v < 6; ++v)
    {
        assert(schedule.earliest[v] == earliest[v]);
        assert(schedule.latest[v] == latest[v]);
    }
    for (int i = 0; i < 8; ++i)
    {
        int from = edges[i].from;
        const GraphArc *arc = test_dag_arc(&graph, from, edges[i].to);
        assert(arc != NULL);
        GraphActivityTimes times = graph_activity_times(&schedule, from, arc);
        assert(times.earliest_start == earliest_start[i]);
        assert(times.latest_start == latest_start[i]);
        assert(times.slack == slack[i]);
    }
}

static void test_schedule_shared_deadline(void)
{
    // Critical branches 4 -> 2 -> 1 and 5 -> 3 -> 1; vertex 0 finishes early.
    const GraphEdge edges[] = {{4, 0, 2}, {4, 2, 0}, {2, 1, 5}, {5, 3, 4}, {3, 1, 1}};
    const int earliest[] = {2, 5, 0, 4, 0, 0, 0};
    const int latest[] = {5, 5, 0, 4, 0, 0, 5};
    const int slack[] = {3, 0, 0, 0, 0};
    GraphList graph;
    GraphSchedule schedule;
    assert(graph_list_build(&graph, 7, true, edges, sizeof edges / sizeof edges[0]));
    assert(graph_critical_schedule(&graph, &schedule));
    assert(schedule.duration == 5);
    for (int v = 0; v < 7; ++v)
    {
        assert(schedule.earliest[v] == earliest[v]);
        assert(schedule.latest[v] == latest[v]);
    }
    for (int i = 0; i < 5; ++i)
    {
        int from = edges[i].from;
        const GraphArc *arc = test_dag_arc(&graph, from, edges[i].to);
        assert(arc != NULL);
        assert(graph_activity_times(&schedule, from, arc).slack == slack[i]);
    }
}

static void test_schedule_boundaries(void)
{
    const GraphEdge long_chain[] = {{0, 1, INT32_MAX}, {1, 2, INT32_MAX}};
    const GraphEdge invalid_duration[] = {{0, 1, 2}, {1, 2, -1}};
    const GraphEdge cycle[] = {{0, 1, 1}, {1, 0, 1}};
    GraphList graph;
    GraphSchedule schedule;

    assert(graph_list_build(&graph, 1, true, NULL, 0));
    assert(graph_critical_schedule(&graph, &schedule));
    assert(schedule.duration == 0 && schedule.earliest[0] == 0 && schedule.latest[0] == 0);

    assert(graph_list_build(&graph, 3, true, long_chain, 2));
    assert(graph_critical_schedule(&graph, &schedule));
    assert(schedule.duration == INT64_C(4294967294));
    assert(schedule.earliest[1] == INT32_MAX && schedule.latest[1] == INT32_MAX);

    assert(graph_list_build(&graph, 3, true, invalid_duration, 2));
    assert(!graph_critical_schedule(&graph, &schedule));
    assert(schedule.duration == INT64_C(4294967294));
    assert(schedule.earliest[1] == INT32_MAX && schedule.latest[1] == INT32_MAX);

    assert(graph_list_build(&graph, 2, true, cycle, 2));
    assert(!graph_critical_schedule(&graph, &schedule));
}

static void test_dag(void)
{
    test_topological_orders();
    test_schedule_course_example();
    test_schedule_shared_deadline();
    test_schedule_boundaries();
}

int main(void)
{
    test_graph_builders();
    test_graph_walks();
    test_mst();
    test_shortest();
    test_dag();
    return 0;
}
