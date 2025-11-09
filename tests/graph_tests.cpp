#include <gtest/gtest.h>
#include "../Graph.h"
#include "../Matrix.h"
#include "../Vector.h"
#include "../Exceptions.h"
#include "../Pair.h"

#include <stdexcept>
#include <sstream>
#include <limits>

template <typename T>
class GraphTests : public ::testing::Test {
protected:
    // Define some common graph structures here if needed,
    // or create them directly in the tests.

    // Example: Adjacency matrix representation of a simple directed triangle 0->1->2->0
    Matrix<T> adj_matrix_triangle_directed() {
        Matrix<T> m(3, 3);
        m.fill(0);
        m[0, 1] = 1; // 0 -> 1
        m[1, 2] = 1; // 1 -> 2
        m[2, 0] = 1; // 2 -> 0
        return m;
    }

    // Example: Adjacency matrix representation of a simple undirected line 0-1-2
    Matrix<T> adj_matrix_line_undirected() {
        Matrix<T> m(3, 3);
        m.fill(0);
        m[0, 1] = 1; m[1, 0] = 1; // 0 - 1
        m[1, 2] = 1; m[2, 1] = 1; // 1 - 2
        return m;
    }

    // Example: Adjacency matrix representation of a DAG 0->1, 0->2, 1->3, 2->3
    Matrix<T> adj_matrix_dag() {
        Matrix<T> m(4, 4);
        m.fill(0);
        m[0, 1] = 1; // 0 -> 1
        m[0, 2] = 1; // 0 -> 2
        m[1, 3] = 1; // 1 -> 3
        m[2, 3] = 1; // 2 -> 3
        return m;
    }

    // Example: Adjacency matrix with weights for Dijkstra
    Matrix<T> adj_matrix_weighted() {
        Matrix<T> m(4, 4);
        m.fill(-1); // Use -1 to represent no edge for Dijkstra test
        m[0, 1] = 2;
        m[0, 2] = 5;
        m[1, 2] = 1;
        m[1, 3] = 6;
        m[2, 3] = 2;
        m[0, 0] = -1; // Ensure diagonal is consistent
        m[1, 1] = -1;
        m[2, 2] = -1;
        m[3, 3] = -1;
        return m;
    }

    void SetUp() override {}
    void TearDown() override {}
};

template <typename T>
Vector<T> create_vertex_list(std::size_t n) {
    Vector<T> vertices(n,0);
    for (std::size_t i = 0; i < n; ++i) {
        vertices[i] = static_cast<T>(i);
    }
    return vertices;
}

using GraphTypes = ::testing::Types<int, long>;
TYPED_TEST_SUITE(GraphTests, GraphTypes);

TYPED_TEST(GraphTests, DefaultConstructor) {
    Graph<TypeParam> graph;
    EXPECT_EQ(0, graph.Vertex_number());
    EXPECT_EQ(0, graph.Edge_number());
    // Default is adjacency matrix
    EXPECT_EQ(0, graph.undelying_matrix_width());
    EXPECT_EQ(0, graph.undelying_matrix_height());
}

TYPED_TEST(GraphTests, AdjacencyMatrixConstructorUndirected) {
    using T = TypeParam;
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    T element00 = graph[0, 0];
    T element01 = graph[0, 1];
    T element02 = graph[0, 2];
    T element10 = graph[1, 0];
    T element11 = graph[1, 1];
    T element12 = graph[1, 2];
    T element20 = graph[2, 0];
    T element21 = graph[2, 1];
    T element22 = graph[2, 2];
    ASSERT_EQ(graph.undelying_matrix_height(), 3);
    ASSERT_EQ(graph.undelying_matrix_width(), 3);
    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(element00,0);
    EXPECT_EQ(element01,1);
    EXPECT_EQ(element02,0);
    EXPECT_EQ(element10,1);
    EXPECT_EQ(element11,0);
    EXPECT_EQ(element12,1);
    EXPECT_EQ(element20,0);
    EXPECT_EQ(element21,1);
    EXPECT_EQ(element22,0);
}



TYPED_TEST(GraphTests, AdjacencyMatrixConstructorDirected) {
    using T = TypeParam;
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, true);
    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    T element00 = graph[0, 0];
    T element01 = graph[0, 1];
    T element02 = graph[0, 2];
    T element10 = graph[1, 0];
    T element11 = graph[1, 1];
    T element12 = graph[1, 2];
    T element20 = graph[2, 0];
    T element21 = graph[2, 1];
    T element22 = graph[2, 2];
    ASSERT_EQ(graph.undelying_matrix_height(), 3);
    ASSERT_EQ(graph.undelying_matrix_width(), 3);
    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(element00,0);
    EXPECT_EQ(element01,-1);
    EXPECT_EQ(element02,0);
    EXPECT_EQ(element10,1);
    EXPECT_EQ(element11,0);
    EXPECT_EQ(element12,-1);
    EXPECT_EQ(element20,0);
    EXPECT_EQ(element21,1);
    EXPECT_EQ(element22,0);
}

TYPED_TEST(GraphTests, IncidenceMatrixConstructorUndirected) {
    using T = TypeParam;
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::incidence_matrix, false);
    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());

    T element00 = graph[0, 0];
    T element01 = graph[0, 1];
    T element10 = graph[1, 0];
    T element11 = graph[1, 1];
    T element20 = graph[2, 0];
    T element21 = graph[2, 1];
    ASSERT_EQ(graph.undelying_matrix_height(), 3);
    ASSERT_EQ(graph.undelying_matrix_width(), 2);
    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(element00,1);
    EXPECT_EQ(element01,0);
    EXPECT_EQ(element10,1);
    EXPECT_EQ(element11,1);
    EXPECT_EQ(element20,0);
    EXPECT_EQ(element21,1);
}

TYPED_TEST(GraphTests, IncidenceMatrixConstructorDirected) {
    using T = TypeParam;
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::incidence_matrix, true);
    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    T element00 = graph[0, 0];
    T element01 = graph[0, 1];
    T element10 = graph[1, 0];
    T element11 = graph[1, 1];
    T element20 = graph[2, 0];
    T element21 = graph[2, 1];
    ASSERT_EQ(graph.undelying_matrix_height(), 3);
    ASSERT_EQ(graph.undelying_matrix_width(), 2);
    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(element00,-1);
    EXPECT_EQ(element01,0);
    EXPECT_EQ(element10,1);
    EXPECT_EQ(element11,-1);
    EXPECT_EQ(element20,0);
    EXPECT_EQ(element21,1);
}

TYPED_TEST(GraphTests, OperatorSubscriptAdjacencyMatrix) {
    using T = TypeParam;
    Vector<TypeParam> vertices = {0, 1};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    ASSERT_EQ(graph.undelying_matrix_height(), 2);
    ASSERT_EQ(graph.undelying_matrix_width(), 2);
    EXPECT_EQ(2, graph.Vertex_number());
    EXPECT_EQ(1, graph.Edge_number());
    T element00 = graph[0, 0];
    T element01 = graph[0, 1];
    T element10 = graph[1, 0];
    T element11 = graph[1, 1];
    EXPECT_EQ(0, element00);
    EXPECT_EQ(1, element01);
    EXPECT_EQ(1, element10);
    EXPECT_EQ(0, element11);
}

TYPED_TEST(GraphTests, OperatorSubscriptIncidenceMatrix) {
    using T = TypeParam;
    Vector<TypeParam> vertices = {0, 1};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::incidence_matrix, false);
    ASSERT_EQ(graph.undelying_matrix_height(), 2);
    ASSERT_EQ(graph.undelying_matrix_width(), 1);
    EXPECT_EQ(2, graph.Vertex_number());
    EXPECT_EQ(1, graph.Edge_number());
    T element00 = graph[0, 0];
    T element10 = graph[1, 0];
    EXPECT_EQ(1, element00);
    EXPECT_EQ(1, element10);
}

TYPED_TEST(GraphTests, VertexNumber) {
    Vector<TypeParam> vertices = {0, 1, 2, 3};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}, {2, 3}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    EXPECT_EQ(4, graph.Vertex_number());
}

TYPED_TEST(GraphTests, EdgeNumber) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}, {0, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    EXPECT_EQ(3, graph.Edge_number());
}

TYPED_TEST(GraphTests, OutputOperatorAdjacencyMatrix) {
    Vector<TypeParam> vertices = {0, 1};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    std::stringstream ss;
    ss << graph;
    const std::string expected_output = "V:2 E:1 D:false\nMh:2 Mw:2\n0 1 \n1 0 \n";
    EXPECT_EQ(expected_output, ss.str());
}

TYPED_TEST(GraphTests, OutputOperatorIncidenceMatrix) {
    Vector<TypeParam> vertices = {0, 1};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::incidence_matrix, false);
    std::stringstream ss;
    ss << graph;
    std::string expected_output = "V:2 E:1 D:false\nMh:2 Mw:1\n1 \n1 \n";
    EXPECT_EQ(expected_output, ss.str());
}

TYPED_TEST(GraphTests, DfsLevelsAdjacencyMatrixSimple) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    std::string expected_output = "Distance of 0 from 0: 0\nDistance of 1 from 0: 1\nDistance of 2 from 0: 2\n";
    EXPECT_EQ(expected_output, graph.dfs_levels(0));
}

TYPED_TEST(GraphTests, DfsLevelsAdjacencyMatrixDisconnected) {
    Vector<TypeParam> vertices = {0, 1, 2, 3};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {2, 3}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    std::string expected_output = "Distance of 0 from 0: 0\nDistance of 1 from 0: 1\n";
    EXPECT_EQ(expected_output, graph.dfs_levels(0));
}

TYPED_TEST(GraphTests, DfsLevelsInvalidRepresentation) {
    Graph<TypeParam> graph;
    ASSERT_THROW(graph.dfs_levels(0), GraphException::GraphError);
}

TYPED_TEST(GraphTests, BfsLevelsAdjacencyMatrixSimple) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    // std::cout << graph;
    graph.changezerostominus1();
    // std::cout << graph;
    std::string expected_output = "Distance of 0 from 0: 0\nDistance of 1 from 0: 1\nDistance of 2 from 0: 2\n";
    auto res = graph.bfs_levels(0);
    EXPECT_EQ(expected_output, res);
}

TYPED_TEST(GraphTests, BfsLevelsAdjacencyMatrixLarge) {
    Matrix<TypeParam> mr2 ({
                             -1, 1, -1, 1,-1, -1, -1, -1,
                             -1, -1, 1, -1, 1, -1, -1, -1,
                             -1, -1, -1, -1,-1,  1, -1, -1,
                             -1, -1, -1, -1,-1, -1, 1, 1,
                             -1, -1, -1, -1,-1, -1, -1, -1,
                             -1, -1, -1, -1,-1, -1, -1, -1,
                             -1, -1, -1, -1,-1, -1, -1, -1,
                             -1, -1, -1, -1,-1, -1, -1, -1,
                     },{8,8});
    Graph<TypeParam> gr2 (mr2, GraphRepresentationType::adjacency_matrix, true);
    std::stringstream actual_output;
    actual_output << gr2.bfs_levels(0);
    std::string expected_output =
            "Distance of 0 from 0: 0\nDistance of 1 from 0: 1\nDistance of 3 from 0: 1\nDistance of 2 from 0: 2\nDistance of 4 from 0: 2\nDistance of 6 from 0: 2\nDistance of 7 from 0: 2\nDistance of 5 from 0: 3\n";
    EXPECT_EQ(expected_output, actual_output.str());
}

TYPED_TEST(GraphTests, BfsLevelsAdjacencyMatrixDisconnected) {
    Vector<TypeParam> vertices = {0, 1, 2, 3};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {2, 3}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    std::string expected_output = "Distance of 0 from 0: 0\nDistance of 1 from 0: 1\n";
    EXPECT_EQ(expected_output, graph.bfs_levels(0));
}

TYPED_TEST(GraphTests, BfsLevelsInvalidRepresentation) {
    Graph<TypeParam> graph;
    ASSERT_THROW(graph.bfs_levels(0), GraphException::GraphError);
}

TYPED_TEST(GraphTests, DijkstraAdjacencyMatrixSimple) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    // Assuming edge weights are 1 in this simple case
    Vector<std::size_t> expected_distances = {0, 1, 2};
    EXPECT_EQ(expected_distances, graph.dijkstra(0));
}

TYPED_TEST(GraphTests, DijkstraAdjacencyMatrixWeighted) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}, {0, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    graph[0, 1] = 10;
    graph[1, 2] = 10;
    graph[0, 2] = 5;
    Vector<std::size_t> expected_distances = {0, 10, 5};
    EXPECT_EQ(expected_distances, graph.dijkstra(0));
}

TYPED_TEST(GraphTests, DijkstraInvalidRepresentation) {
    Graph<TypeParam> graph;
    ASSERT_THROW(graph.dijkstra(0), GraphException::GraphError);
}

TYPED_TEST(GraphTests, IsConnectedAdjacencyMatrixConnected) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    EXPECT_TRUE(graph.IsConnected());
}

TYPED_TEST(GraphTests, IsConnectedAdjacencyMatrixDisconnected) {
    Vector<TypeParam> vertices = {0, 1, 2, 3};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {2, 3}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    EXPECT_FALSE(graph.IsConnected());
}

TYPED_TEST(GraphTests, IsConnectedInvalidRepresentation) {
    Graph<TypeParam> graph;
    ASSERT_THROW(graph.IsConnected(), GraphException::GraphError);
}

TYPED_TEST(GraphTests, IsEulerAdjacencyMatrixEulerian) {
    Vector<TypeParam> vertices = {0, 1, 2, 3};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    EXPECT_FALSE(graph.IsEuler());
}

TYPED_TEST(GraphTests, IsEulerAdjacencyMatrixNotEulerianOddVertices) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    EXPECT_FALSE(graph.IsEuler());
}

TYPED_TEST(GraphTests, IsEulerAdjacencyMatrixEulerian2) {
    Vector<TypeParam> vertices = {0, 1, 2 , 3};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}, {2,3}, {0,3}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    EXPECT_TRUE(graph.IsEuler());
}

TYPED_TEST(GraphTests, IsEulerAdjacencyMatrixEulerianLoop) {
    Vector<TypeParam> vertices = {0, 1, 2 , 3};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 1}, {1, 2}, {2,3}, {3,0}, {2,2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    EXPECT_TRUE(graph.IsEuler());
}

TYPED_TEST(GraphTests, IsEulerAdjacencyMatrixEulerianConnectedNot) {
    Vector<TypeParam> vertices = {0, 1, 2};
    Vector<Pair<TypeParam, TypeParam>> edges = {{0, 0}, {1, 1}, {2,2}};
    Graph<TypeParam> graph(vertices, edges, GraphRepresentationType::adjacency_matrix, false);
    graph.changezerostominus1();
    EXPECT_FALSE(graph.IsEuler());
}

// --- Basic Constructor and Property Tests ---



TYPED_TEST(GraphTests, ConstructorVerticesEdgesAdjacencyDirected) {
    Vector<TypeParam> vertices = create_vertex_list<TypeParam>(3); // 0, 1, 2
    Vector<Pair<TypeParam, TypeParam>> edges;
    edges.push_back({0, 1}); // 0 -> 1
    edges.push_back({1, 2}); // 1 -> 2

    Graph<TypeParam> graph(vertices, edges, adjacency_matrix, true);

    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number()); // Directed edges
    EXPECT_EQ(3, graph.undelying_matrix_height());
    EXPECT_EQ(3, graph.undelying_matrix_width());

    TypeParam element00 = graph[0, 0];
    TypeParam element01 = graph[0, 1]; // Edge 0->1 exists, uses -1 for source in adj matrix constructor
    TypeParam element02 = graph[0, 2];
    TypeParam element10 = graph[1, 0]; // Target of 0->1
    TypeParam element11 = graph[1, 1];
    TypeParam element12 = graph[1, 2]; // Edge 1->2 exists
    TypeParam element20 = graph[2, 0];
    TypeParam element21 = graph[2, 1]; // Target of 1->2
    TypeParam element22 = graph[2, 2];

    EXPECT_EQ(element00, 0);
    EXPECT_EQ(element01, -1);
    EXPECT_EQ(element02, 0);
    EXPECT_EQ(element10, 1);
    EXPECT_EQ(element11, 0);
    EXPECT_EQ(element12, -1);
    EXPECT_EQ(element20, 0);
    EXPECT_EQ(element21, 1);
    EXPECT_EQ(element22, 0);
}

TYPED_TEST(GraphTests, ConstructorVerticesEdgesAdjacencyUndirected) {
    Vector<TypeParam> vertices = create_vertex_list<TypeParam>(3); // 0, 1, 2
    Vector<Pair<TypeParam, TypeParam>> edges;
    edges.push_back({0, 1}); // 0 - 1
    edges.push_back({1, 2}); // 1 - 2

    Graph<TypeParam> graph(vertices, edges, adjacency_matrix, false);

    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(3, graph.undelying_matrix_height());
    EXPECT_EQ(3, graph.undelying_matrix_width());


    TypeParam element00 = graph[0, 0];
    TypeParam element01 = graph[0, 1];
    TypeParam element02 = graph[0, 2];
    TypeParam element10 = graph[1, 0];
    TypeParam element11 = graph[1, 1];
    TypeParam element12 = graph[1, 2];
    TypeParam element20 = graph[2, 0];
    TypeParam element21 = graph[2, 1];
    TypeParam element22 = graph[2, 2];

    EXPECT_EQ(element00, 0);
    EXPECT_EQ(element01, 1); // 0-1
    EXPECT_EQ(element02, 0);
    EXPECT_EQ(element10, 1); // 1-0
    EXPECT_EQ(element11, 0);
    EXPECT_EQ(element12, 1); // 1-2
    EXPECT_EQ(element20, 0);
    EXPECT_EQ(element21, 1); // 2-1
    EXPECT_EQ(element22, 0);
}

TYPED_TEST(GraphTests, ConstructorVerticesEdgesIncidenceDirected) {
    Vector<TypeParam> vertices = create_vertex_list<TypeParam>(3); // 0, 1, 2
    Vector<Pair<TypeParam, TypeParam>> edges;
    edges.push_back({0, 1}); // Edge 0: 0 -> 1
    edges.push_back({1, 2}); // Edge 1: 1 -> 2

    Graph<TypeParam> graph(vertices, edges, incidence_matrix, true);

    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(3, graph.undelying_matrix_height()); // Vertices
    EXPECT_EQ(2, graph.undelying_matrix_width());  // Edges

    // Vertex 0: -1 for edge 0 (outgoing)
    TypeParam element00 = graph[0, 0];
    TypeParam element01 = graph[0, 1];
    EXPECT_EQ(element00, -1);
    EXPECT_EQ(element01, 0);

    // Vertex 1: 1 for edge 0 (incoming), -1 for edge 1 (outgoing)
    TypeParam element10 = graph[1, 0];
    TypeParam element11 = graph[1, 1];
    EXPECT_EQ(element10, 1);
    EXPECT_EQ(element11, -1);

    // Vertex 2: 1 for edge 1 (incoming)
    TypeParam element20 = graph[2, 0];
    TypeParam element21 = graph[2, 1];
    EXPECT_EQ(element20, 0);
    EXPECT_EQ(element21, 1);
}

TYPED_TEST(GraphTests, ConstructorVerticesEdgesIncidenceUndirected) {
    Vector<TypeParam> vertices = create_vertex_list<TypeParam>(3); // 0, 1, 2
    Vector<Pair<TypeParam, TypeParam>> edges;
    edges.push_back({0, 1}); // Edge 0: 0 - 1
    edges.push_back({1, 2}); // Edge 1: 1 - 2

    Graph<TypeParam> graph(vertices, edges, incidence_matrix, false);

    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(3, graph.undelying_matrix_height()); // Vertices
    EXPECT_EQ(2, graph.undelying_matrix_width());  // Edges

    // Vertex 0: 1 for edge 0
    TypeParam element00 = graph[0, 0];
    TypeParam element01 = graph[0, 1];
    EXPECT_EQ(element00, 1);
    EXPECT_EQ(element01, 0);

    // Vertex 1: 1 for edge 0, 1 for edge 1
    TypeParam element10 = graph[1, 0];
    TypeParam element11 = graph[1, 1];
    EXPECT_EQ(element10, 1);
    EXPECT_EQ(element11, 1);

    // Vertex 2: 1 for edge 1
    TypeParam element20 = graph[2, 0];
    TypeParam element21 = graph[2, 1];
    EXPECT_EQ(element20, 0);
    EXPECT_EQ(element21, 1);
}


TYPED_TEST(GraphTests, ConstructorMatrixAdjacencyDirected) {
    Matrix<TypeParam> m = this->adj_matrix_triangle_directed(); // 0->1->2->0
    Graph<TypeParam> graph(m, adjacency_matrix, true);

    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(3, graph.Edge_number()); // 3 directed edges
    EXPECT_EQ(3, graph.undelying_matrix_height());
    EXPECT_EQ(3, graph.undelying_matrix_width());

    // Verify matrix content is preserved
    TypeParam element00 = graph[0, 0];
    TypeParam element01 = graph[0, 1];
    TypeParam element02 = graph[0, 2];
    TypeParam element10 = graph[1, 0];
    TypeParam element11 = graph[1, 1];
    TypeParam element12 = graph[1, 2];
    TypeParam element20 = graph[2, 0];
    TypeParam element21 = graph[2, 1];
    TypeParam element22 = graph[2, 2];

    EXPECT_EQ(element00, 0);
    EXPECT_EQ(element01, 1);
    EXPECT_EQ(element02, 0);
    EXPECT_EQ(element10, 0);
    EXPECT_EQ(element11, 0);
    EXPECT_EQ(element12, 1);
    EXPECT_EQ(element20, 1);
    EXPECT_EQ(element21, 0);
    EXPECT_EQ(element22, 0);
}

TYPED_TEST(GraphTests, ConstructorMatrixAdjacencyUndirected) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected(); // 0-1-2
    Graph<TypeParam> graph(m, adjacency_matrix, false);

    EXPECT_EQ(3, graph.Vertex_number());
    // Edges are counted based on non-zero entries, divided by 2 for undirected
    // m has 4 non-zero entries -> 4/2 = 2 edges.
    EXPECT_EQ(2, graph.Edge_number());
    EXPECT_EQ(3, graph.undelying_matrix_height());
    EXPECT_EQ(3, graph.undelying_matrix_width());

    // Verify matrix content is preserved
    TypeParam element00 = graph[0, 0];
    TypeParam element01 = graph[0, 1];
    TypeParam element02 = graph[0, 2];
    TypeParam element10 = graph[1, 0];
    TypeParam element11 = graph[1, 1];
    TypeParam element12 = graph[1, 2];
    TypeParam element20 = graph[2, 0];
    TypeParam element21 = graph[2, 1];
    TypeParam element22 = graph[2, 2];

    EXPECT_EQ(element00, 0);
    EXPECT_EQ(element01, 1);
    EXPECT_EQ(element02, 0);
    EXPECT_EQ(element10, 1);
    EXPECT_EQ(element11, 0);
    EXPECT_EQ(element12, 1);
    EXPECT_EQ(element20, 0);
    EXPECT_EQ(element21, 1);
    EXPECT_EQ(element22, 0);
}

TYPED_TEST(GraphTests, ConstructorMatrixIncidence) {
    // Construct the incidence matrix corresponding to 0->1, 1->2 (directed)
    Matrix<TypeParam> m(3, 2); // 3 vertices, 2 edges
    m.fill(0);
    m[0, 0] = -1; // V0 out Edge0
    m[1, 0] = 1;  // V1 in Edge0
    m[1, 1] = -1; // V1 out Edge1
    m[2, 1] = 1;  // V2 in Edge1

    Graph<TypeParam> graph(m, incidence_matrix, true);

    EXPECT_EQ(3, graph.Vertex_number());
    EXPECT_EQ(2, graph.Edge_number()); // Width of incidence matrix
    EXPECT_EQ(3, graph.undelying_matrix_height());
    EXPECT_EQ(2, graph.undelying_matrix_width());
    TypeParam element00 = graph[0, 0];
    TypeParam element10 = graph[1, 0];
    TypeParam element11 = graph[1, 1];
    TypeParam element21 = graph[2, 1];

    EXPECT_EQ(element00, -1);
    EXPECT_EQ(element10, 1);
    EXPECT_EQ(element11, -1);
    EXPECT_EQ(element21, 1);
}


TYPED_TEST(GraphTests, CopyConstructor) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected();
    Graph<TypeParam> graph1(m, adjacency_matrix, false);
    Graph<TypeParam> graph2(graph1); // Copy constructor

    EXPECT_EQ(graph1.Vertex_number(), graph2.Vertex_number());
    EXPECT_EQ(graph1.Edge_number(), graph2.Edge_number());
    EXPECT_EQ(graph1.undelying_matrix_height(), graph2.undelying_matrix_height());
    EXPECT_EQ(graph1.undelying_matrix_width(), graph2.undelying_matrix_width());
    TypeParam element12_graph1 = graph1[1, 2];
    TypeParam element12_graph2 = graph2[1, 2];

    EXPECT_EQ(element12_graph1, element12_graph2);

    // Modify copy, check original is unchanged
    graph2[1, 2] = 5;
    TypeParam element12_graph1_2 = graph1[1, 2];
    TypeParam element12_graph2_2 = graph2[1, 2];

    EXPECT_EQ(element12_graph1_2, 1);
    EXPECT_EQ(element12_graph2_2, 5);
}


TYPED_TEST(GraphTests, MoveConstructor) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected();
    Graph<TypeParam> graph1(m, adjacency_matrix, false);
    Graph<TypeParam> graph2(std::move(graph1)); // Move constructor

    EXPECT_EQ(3, graph2.Vertex_number());
    EXPECT_EQ(2, graph2.Edge_number());
    TypeParam element10 = graph2[1, 0];
    EXPECT_EQ(1, element10);

    // undefined after move:
    // EXPECT_EQ(0, graph1.Vertex_number());
}

TYPED_TEST(GraphTests, CopyAssignment) {
    Matrix<TypeParam> m1 = this->adj_matrix_line_undirected();
    Matrix<TypeParam> m2 = this->adj_matrix_triangle_directed();
    Graph<TypeParam> graph1(m1, adjacency_matrix, false);
    Graph<TypeParam> graph2(m2, adjacency_matrix, true);

    graph2 = graph1; // Copy assignment

    EXPECT_EQ(graph1.Vertex_number(), graph2.Vertex_number());
    EXPECT_EQ(graph1.Edge_number(), graph2.Edge_number());
    TypeParam element10_graph1 = graph1[1, 0];
    TypeParam element10_graph2 = graph2[1, 0];

    EXPECT_EQ(element10_graph1, element10_graph2);

    // Modify assigned graph, check original is unchanged
    graph2[1, 0] = 9;
    TypeParam element10_graph1_2 = graph1[1, 0];
    TypeParam element10_graph2_2 = graph2[1, 0];

    EXPECT_EQ(element10_graph1_2, 1);
    EXPECT_EQ(element10_graph2_2, 9);
}


TYPED_TEST(GraphTests, MoveAssignment) {
    Matrix<TypeParam> m1 = this->adj_matrix_line_undirected();
    Matrix<TypeParam> m2 = this->adj_matrix_triangle_directed();
    Graph<TypeParam> graph1(m1, adjacency_matrix, false);
    Graph<TypeParam> graph2(m2, adjacency_matrix, true);

    graph2 = std::move(graph1); // Move assignment

    EXPECT_EQ(3, graph2.Vertex_number());
    EXPECT_EQ(2, graph2.Edge_number()); // Properties from graph1

    TypeParam element10_graph2 = graph2[1, 0];

    EXPECT_EQ(element10_graph2, 1);

    // undef after move
    // EXPECT_EQ(0, graph1.Vertex_number());
}

// --- Operator[] Test ---
TYPED_TEST(GraphTests, OperatorSquareBrackets) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected();
    Graph<TypeParam> graph(m, adjacency_matrix, false);

    // Read access (const)
    const Graph<TypeParam>& const_graph = graph;
    TypeParam element01_const_graph = const_graph[0, 1];
    TypeParam element00_const_graph = const_graph[0, 0];

    EXPECT_EQ(element01_const_graph, 1);
    EXPECT_EQ(element00_const_graph, 0);

    // Write access
    graph[0, 0] = 5;
    TypeParam element00_graph = graph[0, 0];
    TypeParam element00_const_graph_2 = const_graph[0, 0]; // Check via const ref

    EXPECT_EQ(element00_graph, 5);
    EXPECT_EQ(element00_const_graph_2, 5);
}

// --- Adjacency Matrix Algorithm Tests ---

TYPED_TEST(GraphTests, DFSLevels) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected(); // 0-1-2
    Graph<TypeParam> graph(m, adjacency_matrix, false);
    graph.changezerostominus1(); // DFS/BFS expects -1 for no edge

    std::string expected_output_from_0;
    std::stringstream ss0;
    ss0 << "Distance of 0 from 0: 0\n";
    ss0 << "Distance of 1 from 0: 1\n";
    ss0 << "Distance of 2 from 0: 2\n"; // Assuming DFS explores 1 then 2
    expected_output_from_0 = ss0.str();

    // Note: The exact DFS output order can vary depending on implementation details
    // (e.g., stack vs recursion, order of neighbour iteration).
    // This test assumes a specific traversal order. Be prepared to adjust.
    EXPECT_EQ(expected_output_from_0, graph.dfs_levels(0));


    std::string expected_output_from_1;
    std::stringstream ss1;
    ss1 << "Distance of 1 from 1: 0\n";
    ss1 << "Distance of 2 from 1: 1\n"; // Assumes 2 is visited before 0 if iterating 0..N
    ss1 << "Distance of 0 from 1: 1\n";
    expected_output_from_1 = ss1.str();
    EXPECT_EQ(expected_output_from_1, graph.dfs_levels(1));
}

TYPED_TEST(GraphTests, BFSLevels) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected(); // 0-1-2
    Graph<TypeParam> graph(m, adjacency_matrix, false);
    graph.changezerostominus1(); // DFS/BFS expects -1 for no edge

    std::string expected_output_from_0;
    std::stringstream ss0;
    ss0 << "Distance of 0 from 0: 0\n";
    ss0 << "Distance of 1 from 0: 1\n";
    ss0 << "Distance of 2 from 0: 2\n"; // BFS levels are deterministic here
    expected_output_from_0 = ss0.str();

    EXPECT_EQ(expected_output_from_0, graph.bfs_levels(0));

    std::string expected_output_from_1;
    std::stringstream ss1;
    ss1 << "Distance of 1 from 1: 0\n";
    ss1 << "Distance of 0 from 1: 1\n"; // 0 and 2 are at the same level
    ss1 << "Distance of 2 from 1: 1\n";
    expected_output_from_1 = ss1.str();
    EXPECT_EQ(expected_output_from_1, graph.bfs_levels(1));
}


TYPED_TEST(GraphTests, DijkstraSimple) {
    Matrix<TypeParam> m = this->adj_matrix_weighted(); // Uses -1 for no edge, positive weights
    Graph<TypeParam> graph(m, adjacency_matrix, true); // Assume directed for this weighted example

    Vector<std::size_t> distances = graph.dijkstra(0);

    EXPECT_EQ(4, distances.len());
    EXPECT_EQ(0, distances[0]);  // Dist to self
    EXPECT_EQ(2, distances[1]);  // 0 -> 1 (cost 2)
    EXPECT_EQ(3, distances[2]);  // 0 -> 1 -> 2 (cost 2 + 1 = 3) is shorter than 0 -> 2 (cost 5)
    EXPECT_EQ(5, distances[3]);  // 0 -> 1 -> 2 -> 3 (cost 2 + 1 + 2 = 5) is shorter than 0->1->3 (cost 2+6=8)
}

TYPED_TEST(GraphTests, DijkstraUnreachable) {
    Matrix<TypeParam> m(3, 3);
    m.fill(-1); // No edges initially
    m[0, 1] = 1; // 0 -> 1

    Graph<TypeParam> graph(m, adjacency_matrix, true);
    Vector<std::size_t> distances = graph.dijkstra(0);

    EXPECT_EQ(3, distances.len());
    EXPECT_EQ(0, distances[0]);
    EXPECT_EQ(1, distances[1]);
    EXPECT_EQ(std::numeric_limits<std::size_t>::max(), distances[2]); // Vertex 2 is unreachable
}

TYPED_TEST(GraphTests, IsConnected) {
    // Connected graph (line 0-1-2)
    Matrix<TypeParam> m_connected = this->adj_matrix_line_undirected();
    Graph<TypeParam> g_connected(m_connected, adjacency_matrix, false);
    g_connected.changezerostominus1(); // Dijkstra needs -1 for no edge
    EXPECT_TRUE(g_connected.IsConnected());

    // Disconnected graph (0-1 and 2 isolated)
    Matrix<TypeParam> m_disconnected(3, 3);
    m_disconnected.fill(-1);
    m_disconnected[0, 1] = 1; m_disconnected[1, 0] = 1;
    m_disconnected[0,0] = -1; m_disconnected[1,1] = -1; m_disconnected[2,2] = -1;
    Graph<TypeParam> g_disconnected(m_disconnected, adjacency_matrix, false);
    EXPECT_FALSE(g_disconnected.IsConnected());
}

TYPED_TEST(GraphTests, IsSymmetric) {
    // Undirected line graph is symmetric
    Matrix<TypeParam> m_sym = this->adj_matrix_line_undirected();
    Graph<TypeParam> g_sym(m_sym, adjacency_matrix, false); // False doesn't guarantee symmetry check pass
    EXPECT_TRUE(g_sym.IsSymmetric());

    // Directed triangle graph is not symmetric
    Matrix<TypeParam> m_asym = this->adj_matrix_triangle_directed();
    Graph<TypeParam> g_asym(m_asym, adjacency_matrix, true);
    EXPECT_FALSE(g_asym.IsSymmetric());
}

TYPED_TEST(GraphTests, IsEuler) {
    // 1. Triangle 0-1-2-0 (undirected) - Connected, all degrees 2 (even) -> Euler
    Matrix<TypeParam> m_tri_undir(3, 3);
    m_tri_undir.fill(-1);
    m_tri_undir[0, 1] = 1; m_tri_undir[1, 0] = 1;
    m_tri_undir[1, 2] = 1; m_tri_undir[2, 1] = 1;
    m_tri_undir[2, 0] = 1; m_tri_undir[0, 2] = 1;
    m_tri_undir[0,0] = -1; m_tri_undir[1,1] = -1; m_tri_undir[2,2] = -1;
    Graph<TypeParam> g_euler(m_tri_undir, adjacency_matrix, false);
    EXPECT_TRUE(g_euler.IsEuler());

    // 2. Line 0-1-2 (undirected) - Connected, degrees 1, 2, 1 (odd degrees exist) -> Not Euler
    Matrix<TypeParam> m_line_undir = this->adj_matrix_line_undirected();
    Graph<TypeParam> g_not_euler_deg(m_line_undir, adjacency_matrix, false);
     g_not_euler_deg.changezerostominus1();
    EXPECT_FALSE(g_not_euler_deg.IsEuler());

    // 3. Disconnected graph (even if degrees are even) -> Not Euler
    Matrix<TypeParam> m_disconnected_euler(4, 4);
    m_disconnected_euler.fill(-1);
    m_disconnected_euler[0, 1] = 1; m_disconnected_euler[1, 0] = 1; // 0-1
    m_disconnected_euler[2, 3] = 1; m_disconnected_euler[3, 2] = 1; // 2-3
    Graph<TypeParam> g_not_euler_conn(m_disconnected_euler, adjacency_matrix, false);
    EXPECT_FALSE(g_not_euler_conn.IsEuler()); // Fails because IsConnected is false

    // 4. Asymmetric graph -> Throws AsymetricGraph
    Matrix<TypeParam> m_asym = this->adj_matrix_triangle_directed(); // 0->1->2->0
    Graph<TypeParam> g_asym(m_asym, adjacency_matrix, true);
    g_asym.changezerostominus1();
    EXPECT_THROW(g_asym.IsEuler(), GraphException::AsymetricGraph);
}


TYPED_TEST(GraphTests, TopologicalSortingAcyclic) {
    Matrix<TypeParam> m_dag = this->adj_matrix_dag(); // 0->1, 0->2, 1->3, 2->3
    Graph<TypeParam> graph(m_dag, adjacency_matrix, true);
    graph.changezerostominus1(); // Needs -1 for non-edges

    Vector<TypeParam> sorted_order = graph.topological_sorting();
    EXPECT_FALSE(sorted_order.empty());
    EXPECT_EQ(4, sorted_order.len());

    // Check if the order is valid (u comes before v for every edge u->v)
    // Possible valid orders: 0, 1, 2, 3 or 0, 2, 1, 3
    // We check the dependencies are met.
    std::unordered_map<TypeParam, size_t> pos;
    for(size_t i = 0; i < sorted_order.len(); ++i) {
        pos[sorted_order[i]] = i;
    }

    EXPECT_LT(pos[0], pos[1]); // 0->1
    EXPECT_LT(pos[0], pos[2]); // 0->2
    EXPECT_LT(pos[1], pos[3]); // 1->3
    EXPECT_LT(pos[2], pos[3]); // 2->3

    EXPECT_TRUE(graph.IsAcyclic());
}

TYPED_TEST(GraphTests, TopologicalSortingCyclic) {
    Matrix<TypeParam> m_cyclic = this->adj_matrix_triangle_directed(); // 0->1->2->0
    Graph<TypeParam> graph(m_cyclic, adjacency_matrix, true);
    graph.changezerostominus1();

    Vector<TypeParam> sorted_order = graph.topological_sorting();
    EXPECT_TRUE(sorted_order.empty()); // Should return empty for cyclic graphs

    EXPECT_FALSE(graph.IsAcyclic());
}


// --- Utility and Manipulation Tests ---

TYPED_TEST(GraphTests, ChangeZerosToMinusOne) {
    Matrix<TypeParam> m(2, 2);
    m.fill(0);
    m[0, 1] = 1; // 0 -> 1 (or 0-1 if undirected)

    Graph<TypeParam> graph(m, adjacency_matrix, true);
    TypeParam element00_before = graph[0, 0];
    TypeParam element01_before = graph[0, 1];
    TypeParam element10_before = graph[1, 0];
    TypeParam element11_before = graph[1, 1];

    EXPECT_EQ(element00_before, 0);
    EXPECT_EQ(element01_before, 1);
    EXPECT_EQ(element10_before, 0);
    EXPECT_EQ(element11_before, 0);

    graph.changezerostominus1();

    TypeParam element00_after = graph[0, 0];
    TypeParam element01_after = graph[0, 1]; // Non-zero unchanged
    TypeParam element10_after = graph[1, 0];
    TypeParam element11_after = graph[1, 1];

    EXPECT_EQ(element00_after, -1);
    EXPECT_EQ(element01_after, 1);
    EXPECT_EQ(element10_after, -1);
    EXPECT_EQ(element11_after, -1);
}

TYPED_TEST(GraphTests, NewVertex) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected(); // 0-1-2 (size 3x3)
    Graph<TypeParam> graph(m, adjacency_matrix, false);

    // Add vertex 3. Connect: 1->3 (weight 1), 3->2 (weight 1), 3-3 loop (weight 1)
    // Weights order: v0u, v1u, v2u, uv0, uv1, uv2, uu (u is new vertex 3)
    Vector<TypeParam> weights;
    weights.push_back(0);  // 0 -> 3 (no edge)
    weights.push_back(1);  // 1 -> 3
    weights.push_back(0);  // 2 -> 3 (no edge)
    weights.push_back(0);  // 3 -> 0 (no edge)
    weights.push_back(0);  // 3 -> 1 (no edge - assuming directed add for simplicity here, even if base graph is undirected)
    weights.push_back(1);  // 3 -> 2
    weights.push_back(1);  // 3 -> 3 loop
    // Note: The interpretation of weights might need clarification if the graph is undirected.
    // This test assumes the weights array defines directed edges TO and FROM the new vertex.

    Graph<TypeParam> new_graph = graph.New_vertex(weights);

    EXPECT_EQ(4, new_graph.Vertex_number());
    EXPECT_EQ(4, new_graph.undelying_matrix_height());
    EXPECT_EQ(4, new_graph.undelying_matrix_width());

    // Check old connections
    TypeParam element01_new_graph = new_graph[0, 1];
    TypeParam element10_new_graph = new_graph[1, 0];
    TypeParam element12_new_graph = new_graph[1, 2];
    TypeParam element21_new_graph = new_graph[2, 1];

    // Check new connections (based on weights interpretation)
    TypeParam element13_new_graph = new_graph[1, 3]; // 1 -> 3
    TypeParam element32_new_graph = new_graph[3, 2]; // 3 -> 2
    TypeParam element33_new_graph = new_graph[3, 3]; // 3 -> 3

    // Check others are 0 (or potentially -1 if changezerostominus1 was involved)
    TypeParam element03_new_graph = new_graph[0, 3];
    TypeParam element23_new_graph = new_graph[2, 3];
    TypeParam element30_new_graph = new_graph[3, 0];
    TypeParam element31_new_graph = new_graph[3, 1];

    EXPECT_EQ(element01_new_graph, 1);
    EXPECT_EQ(element10_new_graph, 1);
    EXPECT_EQ(element12_new_graph, 1);
    EXPECT_EQ(element21_new_graph, 1);

    EXPECT_EQ(element13_new_graph, 1);
    EXPECT_EQ(element32_new_graph, 1);
    EXPECT_EQ(element33_new_graph, 1);

    EXPECT_EQ(element03_new_graph, 0);
    EXPECT_EQ(element23_new_graph, 0);
    EXPECT_EQ(element30_new_graph, 0);
    EXPECT_EQ(element31_new_graph, 0);
}

TYPED_TEST(GraphTests, DeleteVertex) {
    Matrix<TypeParam> m = this->adj_matrix_line_undirected(); // 0-1-2
    Graph<TypeParam> graph(m, adjacency_matrix, false);

    // Delete vertex 1
    Graph<TypeParam> new_graph = graph.delete_vertex(1);

    EXPECT_EQ(2, new_graph.Vertex_number());
    EXPECT_EQ(2, new_graph.undelying_matrix_height());
    EXPECT_EQ(2, new_graph.undelying_matrix_width());

    // Original vertex 0 is now vertex 0
    // Original vertex 2 is now vertex 1
    TypeParam element00_new_graph = new_graph[0, 0]; // Was graph[0,0]
    TypeParam element01_new_graph = new_graph[0, 1]; // Was graph[0,2]
    TypeParam element10_new_graph = new_graph[1, 0]; // Was graph[2,0]
    TypeParam element11_new_graph = new_graph[1, 1]; // Was graph[2,2]

    EXPECT_EQ(element00_new_graph, 0);
    EXPECT_EQ(element01_new_graph, 0);
    EXPECT_EQ(element10_new_graph, 0);
    EXPECT_EQ(element11_new_graph, 0);

    // Check edges involving vertex 1 are gone
}

TYPED_TEST(GraphTests, DeleteLastVertexThrows) {
    Matrix<TypeParam> m(1, 1);
    m[0,0] = 0;
    Graph<TypeParam> graph(m, adjacency_matrix, false);
    EXPECT_THROW(graph.delete_vertex(0), GraphException::GraphError);
}


// --- Exception Tests ---

TYPED_TEST(GraphTests, IncompatibleRepresentationThrows) {
    // Create an incidence matrix graph
    Vector<TypeParam> vertices = create_vertex_list<TypeParam>(2);
    Vector<Pair<TypeParam, TypeParam>> edges;
    edges.push_back({0, 1});
    Graph<TypeParam> graph(vertices, edges, incidence_matrix, true);

    // Functions requiring adjacency_matrix should throw
    EXPECT_THROW(graph.dfs_levels(0), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.bfs_levels(0), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.dijkstra(0), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.IsConnected(), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.IsEuler(), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.IsSymmetric(), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.IsAcyclic(), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.topological_sorting(), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.changezerostominus1(), GraphException::IncompatibleGraphRepresentation);
    EXPECT_THROW(graph.New_vertex(Vector<TypeParam>(2,0)), GraphException::IncompatibleGraphRepresentation); // Empty weights, but type matters
    EXPECT_THROW(graph.delete_vertex(0), GraphException::IncompatibleGraphRepresentation);

     // Constructor with unknown type
    EXPECT_THROW(Graph<TypeParam>(vertices, edges, (GraphRepresentationType)99, true), GraphException::IncompatibleGraphRepresentation);

}

TYPED_TEST(GraphTests, EmptyGraphAlgorithmThrows) {
    Graph<TypeParam> graph; // Default constructor -> empty adjacency matrix graph

    EXPECT_THROW(graph.dfs_levels(0), GraphException::GraphError);
    EXPECT_THROW(graph.bfs_levels(0), GraphException::GraphError);
    EXPECT_THROW(graph.dijkstra(0), GraphException::GraphError);
    // IsConnected might not throw, just return true/false based on Dijkstra on 0 nodes - check impl. (current impl throws)
    EXPECT_THROW(graph.IsConnected(), GraphException::GraphError);
     // IsEuler depends on IsConnected, which throws
    EXPECT_THROW(graph.IsEuler(), GraphException::GraphError);
    // IsSymmetric might work on 0x0 matrix (returns true) - check impl. (current impl works)
    EXPECT_NO_THROW(graph.IsSymmetric());
    EXPECT_TRUE(graph.IsSymmetric()); // 0x0 is symmetric
    // IsAcyclic depends on topological_sorting - check impl. (current impl works)
    EXPECT_NO_THROW(graph.IsAcyclic());
    EXPECT_TRUE(graph.IsAcyclic()); // 0x0 is acyclic
    // topological_sorting on 0x0 matrix should return empty vector - check impl. (current impl works)
    EXPECT_NO_THROW(graph.topological_sorting());
    EXPECT_TRUE(graph.topological_sorting().empty());
}

TYPED_TEST(GraphTests, NewVertexIncorrectWeightsThrows) {
    Matrix<TypeParam> m(2, 2); // 2x2 graph
    Graph<TypeParam> graph(m, adjacency_matrix, false);
    Vector<TypeParam> wrong_weights(4,1); // Should be 2*2+1 = 5
    EXPECT_THROW(graph.New_vertex(wrong_weights), GraphException::GraphError);
}