/**
 * @file Graph.h
 * @brief Defines a template-based graph data structure and related algorithms.
 *
 * This file provides an implementation of a graph class that can be
 * represented using either an adjacency matrix or an incidence matrix.
 * It includes functionalities for graph manipulation and common graph
 * algorithms such as Depth-First Search (DFS), Breadth-First Search (BFS),
 * Dijkstra's algorithm, connectivity checking, Euler path/circuit detection,
 * symmetry checking, acyclicity detection, and topological sorting.
 */

#ifndef QVMLBR_GRAPH_H
#define QVMLBR_GRAPH_H

#include "Matrix.h"
#include "Vector.h"
#include "Exceptions.h"
#include "Concepts.h"
#include "Queue.h"

/**
 * @brief Enumeration defining the possible representations of a graph.
 */
enum GraphRepresentationType {
    /**< The graph is represented using an incidence matrix. */
    incidence_matrix,
    /**< The graph is represented using an adjacency matrix. */
    adjacency_matrix
};

/**
 * @brief A template class representing a graph.
 *
 * The `Graph` class can store graphs using either an adjacency matrix or
 * an incidence matrix representation. It provides various methods for
 * graph manipulation and analysis, including traversal algorithms,
 * connectivity checks, and structural property verifications.
 *
 * @tparam T The underlying integral type used to represent edge weights
 * or adjacency/incidence information in the graph matrices.
 * Requires `std::is_integral_v<T>` and `std::is_signed_v<T>` to be true.
 */
template <typename T> requires std::is_integral_v<T> && std::is_signed_v<T>
class Graph : private Matrix<T>{
private:
    /// The number of vertices in the graph.
    std::size_t vertices;
    /// The number of edges in the graph.
    std::size_t edges;
    /// Indicates whether the graph is directed (true) or undirected (false).
    bool directed;
    /// The current representation type of the graph (adjacency or incidence matrix).
    GraphRepresentationType representationType;
public:
    /**
     * @brief Default constructor for an empty graph.
     *
     * Initializes an empty graph with no vertices or edges, using an
     * adjacency matrix representation and considering it as undirected.
     */
    explicit Graph() : Matrix<T>(), vertices(0), edges(0), directed(false) { //0 arg constructor
        representationType = adjacency_matrix;
    }

    /**
     * @brief Constructs a graph from a list of vertices and edges.
     *
     * Creates a graph based on the provided vertices and edges, using the
     * specified representation type and directedness.
     *
     * @param l_vertices A vector containing the identifiers of the vertices.
     * It is expected to contain natural numbers from 0 to
     * `l_vertices.len() - 1`.
     * @param l_edges A vector of pairs, where each pair represents an edge.
     * For a directed graph, the first element of the pair is the
     * source vertex, and the second is the destination. For an
     * undirected graph, the order does not matter.
     * @param desiredrepresentationtype The desired representation type for the graph
     * (adjacency or incidence matrix).
     * @param l_directed True if the graph is directed, false otherwise.
     * @throws GraphException::IncompatibleGraphRepresentation If an unknown
     * representation type is provided.
     */
    Graph(const Vector<T>& l_vertices, const Vector<Pair<T,T>>& l_edges, const GraphRepresentationType desiredrepresentationtype, const bool l_directed) : Matrix<T>(), vertices(l_vertices.len()), edges(l_edges.len()), directed(l_directed), representationType(desiredrepresentationtype) {
        if (desiredrepresentationtype == GraphRepresentationType::incidence_matrix)
        {
            Matrix<T>::_resize(l_vertices.len(), l_edges.len());
            this->fill(0);
            auto it = l_edges.begin();
            auto ed = l_edges.end();
            std::size_t count = 0;
            for (;it != ed;++it) {
                auto i = *it;
                //uv edge leaves u, so on u it should be -1
                operator[](i.second(), count) = 1;
                if(l_directed)
                    operator[](i.first(), count) = -1;
                else
                    operator[](i.first(), count) = 1;
                count++;
            }
        }
        else if (desiredrepresentationtype == GraphRepresentationType::adjacency_matrix)
        {
            Matrix<T>::_resize(l_vertices.len(),l_vertices.len());
            this->fill(0);
            auto it = l_edges.begin();
            auto ed = l_edges.end();
            for (;it != ed;++it) {
                auto i = *it;
                //uv edge leaves u, so on u it should be -1
                operator[](i.second(), i.first()) = 1;
                if(l_directed)
                    operator[](i.first(), i.second()) = -1;
                else
                    operator[](i.first(), i.second()) = 1;
            }
        }
        else
            throw GraphException::IncompatibleGraphRepresentation("Unknown representation");
    }

    /**
     * @brief Constructs a graph from an existing matrix.
     *
     * Creates a graph based on a provided matrix, interpreting it according
     * to the specified representation type and directedness. For an adjacency
     * matrix, a non-zero entry typically indicates the presence of an edge.
     * For an incidence matrix, rows represent vertices and columns represent
     * edges, with entries indicating the relationship (e.g., -1 for outgoing,
     * 1 for incoming).
     *
     * @param matr The matrix representing the graph.
     * @param desiredrepresentationtype The interpretation of the matrix
     * (adjacency or incidence matrix).
     * @param l_directed True if the graph is directed, false otherwise.
     * @throws GraphException::IncompatibleGraphRepresentation If an unknown
     * representation type is provided or if the
     * edge count in an undirected adjacency
     * matrix is inconsistent.
     */
    Graph(const Matrix<T>& matr, const GraphRepresentationType desiredrepresentationtype, const bool l_directed) : Matrix<T>(matr), vertices(matr.Height()), edges(0), directed(l_directed), representationType(desiredrepresentationtype) {
        if (desiredrepresentationtype == GraphRepresentationType::adjacency_matrix){
            //0 if edge not present
            for (auto it = Matrix<T>::begin(); it != Matrix<T>::end();++it ){
                if (*it != 0)
                    edges++;
            }
            for (std::size_t i = 0; i < Matrix<T>::width; i++){
                if (operator[](i,i) != 0)
                    edges++; //loop edges count twice
            }
            if (!directed){
                if (edges%2 != 0)
                    throw GraphException::IncompatibleGraphRepresentation("Graph edge count wrong!");
                edges = edges/2;
            }
        }
        else if (desiredrepresentationtype == GraphRepresentationType::incidence_matrix){
            edges = matr.Width();
        }
        else
            throw GraphException::IncompatibleGraphRepresentation("Unknown representation type!");
    }

    /**
     * @brief Default destructor.
     */
    ~Graph() = default;

    /**
     * @brief Default copy constructor.
     * @param other The Graph object to copy.
     */
    Graph(const Graph<T>& other) = default;

    /**
     * @brief Default move constructor.
     * @param other The Graph object to move from.
     */
    Graph(Graph<T>&& other) noexcept = default;

    /**
     * @brief Default copy assignment operator.
     * @param other The Graph object to copy from.
     * @return A reference to the copied Graph object.
     */
    Graph<T>& operator=(const Graph<T>& other) = default;

    /**
     * @brief Default move assignment operator.
     * @param other The Graph object to move from.
     * @return A reference to the moved-to Graph object.
     */
    Graph<T>& operator=(Graph<T>&& other) noexcept = default;

    /**
     * @brief Accesses a specific element of the underlying matrix (const version).
     *
     * Provides read-only access to the element at the specified row and column
     * of the graph's matrix representation.
     *
     * @param index_x The row index.
     * @param index_y The column index.
     * @return A constant reference to the element at the specified indices.
     * @throws std::exception If the graph representation type is not
     * adjacency_matrix or incidence_matrix.
     */
    const T& operator[](const std::size_t index_x, const std::size_t index_y) const noexcept {
        //Note: no need to add override because the inheritance is private
        if(representationType != incidence_matrix && representationType != adjacency_matrix)
            throw;
        return Matrix<T>::buffer[index_x*Matrix<T>::width+index_y];
    }

    /**
     * @brief Accesses a specific element of the underlying matrix (non-const version).
     *
     * Provides read and write access to the element at the specified row and
     * column of the graph's matrix representation.
     *
     * @param index_x The row index.
     * @param index_y The column index.
     * @return A reference to the element at the specified indices.
     * @throws std::exception If the graph representation type is not
     * adjacency_matrix or incidence_matrix.
     */
    T& operator[](const std::size_t index_x, const std::size_t index_y) noexcept {
        if(representationType != GraphRepresentationType::incidence_matrix && representationType != GraphRepresentationType::adjacency_matrix)
            throw;
        return Matrix<T>::buffer[index_x*Matrix<T>::width+index_y];
    }

    /**
     * @brief Returns the number of vertices in the graph.
     * @return The number of vertices.
     */
    [[nodiscard]] std::size_t Vertex_number() const {
        return vertices;
    }

    /**
     * @brief Returns the number of edges in the graph.
     * @return The number of edges.
     */
    [[nodiscard]] std::size_t Edge_number() const {
        return edges;
    }

    /**
     * @brief Returns the width (number of columns) of the underlying matrix.
     * @return The width of the matrix.
     */
    [[nodiscard]] std::size_t undelying_matrix_width() const {
        return Matrix<T>::width;
    }

    /**
     * @brief Returns the height (number of rows) of the underlying matrix.
     * @return The height of the matrix.
     */
    [[nodiscard]] std::size_t undelying_matrix_height() const {
        return Matrix<T>::height;
    }

    /**
    * @brief Overloads the output stream operator for printing a graph.
    *
    * @tparam T The type of elements stored in the graph.
    * @param ostream The output stream.
    * @param graph The graph to print.
    * @return The output stream.
    */
    friend std::ostream& operator<<(std::ostream& ostream, const Graph<T>& graph) requires Printable<T> {
        ostream << "V:" << graph.Vertex_number() << " E:" << graph.Edge_number() << " D:" << std::boolalpha << graph.directed << '\n';
        ostream << "Mh:" << graph.undelying_matrix_height() << " Mw:" << graph.undelying_matrix_width() << '\n';
        auto width = graph.Width();
        auto height = graph.Height();
        for (std::size_t i = 0; i < height; ++i) {
            for (std::size_t j = 0; j < width; ++j) {
                ostream << graph[i, j] << ' ';
            }
            ostream << '\n';
        }
        return ostream;
    }
    //==============================================================

    /**
     * @brief Performs a Depth-First Search (DFS) starting from a given vertex and
     * returns the distance (level) of each reachable vertex from the starting vertex.
     *
     * This function is only applicable when the graph is represented by an
     * adjacency matrix. The distance is the number of edges traversed from the
     * starting vertex.
     *
     * @param vertex_first The index of the starting vertex for the DFS.
     * @return A string containing the DFS levels of each reachable vertex.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     * @throws GraphException::GraphError If the graph is empty.
     */
    [[nodiscard]] std::string dfs_levels(std::size_t vertex_first) const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");

        if (Matrix<T>::width == 0){
            throw GraphException::GraphError("Empty graph cannot be searched!");
        }
        std::stringstream res;
        //vertex has 0-based indexing always
        Vector<T> depth (Vertex_number(), -1);

        Vector<T> seen(Vertex_number(), 0);

        Vector<T> todo;
        todo.push_back(vertex_first);
        T currently_examined;
        depth[vertex_first] = 0;
        seen[vertex_first] = 1;
        while(!todo.empty()) {
            currently_examined = todo.pop_back();
            res << "Distance of " <<
                currently_examined << " from " << vertex_first <<
                ": " << depth[currently_examined] << '\n';

            for (T i = 0; i < Vertex_number(); ++i) {
                T edge_cost = operator[](currently_examined, i);
                if (edge_cost != -1 && seen[i] != 1) {
                    seen[i] = 1;
                    depth[i] = depth[currently_examined] + 1;
                    todo.push_back(i);
                }
            }
        }
        return res.str();
    }

    /**
     * @brief Performs a Breadth-First Search (BFS) starting from a given vertex and
     * returns the distance (level) of each reachable vertex from the starting vertex.
     *
     * This function is only applicable when the graph is represented by an
     * adjacency matrix. The distance is the number of edges traversed from the
     * starting vertex.
     *
     * @param vertex_first The index of the starting vertex for the BFS.
     * @return A string containing the BFS levels of each reachable vertex.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     * @throws GraphException::GraphError If the graph is empty.
     */
    [[nodiscard]] std::string bfs_levels(std::size_t vertex_first) const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");

        if (Matrix<T>::width == 0){
            throw GraphException::GraphError("Empty graph cannot be searched!");
        }
        std::stringstream res;
        //vertex has 0-based indexing always

        Vector<bool> seen (Vertex_number(), false);
        Queue<T> current_level;
        Queue<T> next_level;
        current_level.push(vertex_first);
        T currently_examined;
        seen[vertex_first] = true;
        std::size_t distance = 0;
        while(!current_level.IsEmpty() || !next_level.IsEmpty()) {
            if(current_level.IsEmpty()) {
                distance++;
                current_level.rob_from(std::move(next_level));
            }
            currently_examined = current_level.pop_start();
            res << "Distance of " <<
                currently_examined << " from " << vertex_first <<
                ": " << distance << '\n';

            for (std::size_t i = 0; i < Vertex_number(); i++) {
                T edge_cost = operator[](currently_examined, i);
                if (edge_cost != -1 && !seen[i]) {
                    seen[i] = true;
                    next_level.push(i);
                }
            }
        }
        return res.str();
    }

    /**
     * @brief Implements Dijkstra's algorithm to find the shortest distances from a
     * starting vertex to all other vertices in the graph.
     *
     * This function assumes that the graph is represented by an adjacency matrix
     * where `operator[](u, v)` returns the weight of the edge from vertex `u` to
     * vertex `v`, or -1 if no edge exists. Edge weights are assumed to be non-negative.
     *
     * @param start The index of the starting vertex.
     * @return A vector where each element at index `i` represents the shortest
     * distance from the `start` vertex to vertex `i`. If a vertex is
     * unreachable, its distance will be `std::numeric_limits<std::size_t>::max()`.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     * @throws GraphException::GraphError If the graph is empty.
     */
    Vector<std::size_t> dijkstra(T start) const {
       if (representationType != GraphRepresentationType::adjacency_matrix)
           throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");
       if (Matrix<T>::width == 0){
           throw GraphException::GraphError("Empty graph cannot be searched!");
       }
       Vector<bool> finished (Matrix<T>::width, false);
       Vector<std::size_t> distance_from_start (Matrix<T>::width, std::numeric_limits<std::size_t>::max());
       distance_from_start[start] = 0;
       T current = start;
       for (std::size_t i = 0; i < Matrix<T>::width; ++i) {
           for (std::size_t j = 0; j < Matrix<T>::height; ++j) {
               if ( !finished[j] && operator[](current, j) != -1 ) {
                   distance_from_start[j] = std::min(
                           distance_from_start[j],
                           distance_from_start[current] + operator[](current, j)
                   );
               }
           }
           finished[current] = true;
           bool is_good_next = false;
           T next = 0;
           std::size_t tries = 0;
           while(!is_good_next) {
               if(tries == Matrix<T>::width) {
                   return distance_from_start;
               }
               if(finished[next] == false && distance_from_start[next] != std::numeric_limits<std::size_t>::max()) {
                   is_good_next = true;
                   break;
               }
               ++next;
               ++tries;
           }
           current = next;
       }
       return distance_from_start;
    }

    /**
     * @brief Checks if the graph is connected.
     *
     * A graph is connected if there is a path between every pair of vertices.
     * This function uses Dijkstra's algorithm starting from the first vertex
     * (index 0) to determine if all other vertices are reachable.
     *
     * @return True if the graph is connected, false otherwise.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     */
    [[nodiscard]] bool IsConnected() const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");
        const std::size_t dim = Matrix<T>::width;
        Vector<std::size_t> distances = dijkstra(0);
        for (std::size_t i = 0; i < dim; ++i) {
            if(distances[i] == std::numeric_limits<std::size_t>::max()){
                return false;
            }
        }
        return true;
    }

    /**
     * @brief Checks if the graph has an Eulerian circuit.
     *
     * An undirected graph has an Eulerian circuit if and only if it is connected
     * and every vertex has an even degree. This function first checks if the
     * graph is symmetric (undirected representation), then if it's connected,
     * and finally if all vertices have an even degree.
     *
     * @return True if the graph has an Eulerian circuit, false otherwise.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     * @throws GraphException::AsymetricGraph If the graph is not symmetric (not undirected).
     */
    [[nodiscard]] bool IsEuler() const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");
        if(!IsSymmetric()) {
            throw GraphException::AsymetricGraph("Euler graph checking works only on symmetric graphs!");
        }
        //check if connected:
        if(!IsConnected())
            return false;
        //graph is connected, check if each vertex has an even degree
        std::size_t isodd = 0;
        for (std::size_t i = 0; i < Matrix<T>::height; ++i) {
            std::size_t edgefrom_i = 0;
            for (std::size_t j = 0; j < Matrix<T>::width; ++j) {
                if(operator[](i,j) != -1) {
                    edgefrom_i++;
                }
                if(operator[](i,j) != -1 && i == j) {
                    edgefrom_i++; //loops should count twice
                }
            }
            isodd += edgefrom_i % 2;
        }
        if(isodd == 0) {
            return true;
        }
        return false;
    }

    /**
     * @brief Checks if the adjacency matrix of the graph is symmetric.
     *
     * For an undirected graph represented by an adjacency matrix, the matrix
     * should be symmetric (i.e., `matrix[i][j] == matrix[j][i]` for all `i` and `j`).
     *
     * @return True if the adjacency matrix is symmetric, false otherwise.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     */
    [[nodiscard]] bool IsSymmetric() const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");
        const std::size_t dim = Matrix<T>::width;
        if (dim == 0 || dim == 1)
            return true;
        for (std::size_t i = 0; i < dim-1; ++i) {
            for (std::size_t j = i+1; j < dim; ++j) {
                if(operator[](i,j) != operator[](j,i))
                    return false;
            }
        }
        return true;
    }

    /**
     * @brief Checks if the graph is acyclic (contains no cycles).
     *
     * This function attempts to perform a topological sort on the graph. If a
     * topological sort can be performed (i.e., the resulting vector is not empty),
     * then the graph is acyclic.
     *
     * @return True if the graph is acyclic, false otherwise.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     */
    [[nodiscard]] bool IsAcyclic() const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");
        if (Matrix<T>::width == 0)
            return true;

        if(Vector<T> top = topological_sorting(); top.empty())
            return false;
        return true;
    }

    /**
     * @brief Performs a topological sort of the graph.
     *
     * A topological sort is a linear ordering of vertices such that for every
     * directed edge from vertex `u` to vertex `v`, `u` comes before `v` in the
     * ordering. This is only possible for directed acyclic graphs (DAGs). If the
     * graph contains a cycle, an empty vector is returned.
     *
     * @return A vector containing the topologically sorted order of vertices.
     * Returns an empty vector if the graph contains a cycle.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     */
    Vector<T> topological_sorting() const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");

        std::size_t dim = Matrix<T>::width;
        Vector<bool> sorted (dim, false);
        Vector<T> order (dim, 0);
        std::size_t i;
        for ( i = 0; i < dim; ++i) {
            //interating over the order
            std::size_t goodvertex = dim;
            for (std::size_t j = 0; j < dim; ++j) {
                if (sorted[j])
                    continue;
                bool isjgood = true;
                //check if jth vertex is okay
                for (std::size_t k = 0; k < dim; ++k) {
                    //j must have no in-edges
                    if( operator[](k,j) != -1 && !sorted[k]) {
                        //if there is an edge from k to j - j has an in edge
                        isjgood = false;
                    }
                }
                if(isjgood) {
                    goodvertex = j;
                    break;
                }
            }
            if (goodvertex < dim) {
                //j was good
                order[i] = goodvertex;
                //mark j as sorted
                sorted[goodvertex] = true;
            }
            else {
                //there was no j that is good - graph has a cycle
                break;
            }
        }
        if (i < dim) {
            //graph had a cycle
            order.clear();
            return order;
            // throw GraphException::GraphError("Graph had a cycle!");
        }
        //graph did not have a cycle
        return order;
    }

    /**
     * @brief Changes all zero entries in the adjacency matrix to -1.
     *
     * This can be useful for representing the absence of an edge with a specific
     * value. This operation is only applicable when the graph is represented
     * by an adjacency matrix.
     *
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     */
    void changezerostominus1() {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("This function is only available on adjacency matrices!");
        for (std::size_t i = 0; i < Matrix<T>::height; ++i) {
            for (std::size_t j = 0; j < Matrix<T>::width; ++j) {
                if (0 == operator[](i,j))
                    operator[](i,j) = -1;
            }
        }
    }

    /**
     * @brief Prints a topological ordering of vertices to the output stream.
     *
     * If the provided topological ordering is empty (indicating a cycle), it
     * prints "NULL". Otherwise, it prints the vertices in the order, separated
     * by "->".
     *
     * @param topological_ordering A vector containing the topological order of vertices.
     * @param os The output stream to write to (defaults to `std::cout`).
     */
    static void print_topological_order(Vector<T> topological_ordering, std::ostream& os = std::cout) {
        if (topological_ordering.empty()) {
            os << "NULL\n";
            return;
        }
        for (std::size_t i = 0; i < topological_ordering.len()-1; i++) {
            os << topological_ordering[i] << "->";
        }
        os << topological_ordering[topological_ordering.len()-1];
        os << '\n';
    }

    /**
     * @brief Creates a new graph by adding a new vertex to the current graph.
     *
     * This function adds a new vertex and connects it to existing vertices based
     * on the provided weights. The weights array specifies the weights of the
     * edges between the new vertex and the existing ones.
     *
     * @param weights A vector of weights. For a graph with `n` vertices, this
     * vector should have a length of `2*n + 1`. The first `n` elements
     * represent the weights of edges from existing vertices to the new vertex,
     * the next `n` elements represent the weights of edges from the new vertex
     * to the existing vertices, and the last element is the weight of a
     * self-loop on the new vertex.
     * @return A new `Graph` object with the added vertex and edges.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     * @throws GraphException::GraphError If the size of the `weights` vector is
     * incorrect.
     */
    Graph<T> New_vertex(const Vector<T>& weights) const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("");
        if (weights.len() != Matrix<T>::Width()*2+1)
            throw GraphException::GraphError("");
        //weights is an int array with lenght: 2*graph->width+1 (the +1 is last),
        //contains v1u, v2u, v3u, .., uv1, uv2, uv3, ..., uu where u is the new vertex
        Vector<T> col;
        Vector<T> row_new;
        for (std::size_t i = 0; i < Matrix<T>::Width(); ++i) {
            col.push_back(weights[i]);
        }
        for (std::size_t i = Matrix<T>::Width(); i < weights.len(); ++i) {
            row_new.push_back(weights[i]);
        }
        auto temp = Matrix<T>::Add_new_column(col);
        auto temp2 = temp.Add_new_row(row_new);
        Graph<T> new_graph(temp2, GraphRepresentationType::adjacency_matrix, directed);
        return new_graph;
        /*matrix_t * new = constructor_empty(graph->width+1, graph->width+1);
        for (std::size_t i = 0; i < graph->height; ++i) {
            for (std::size_t j = 0; j < graph->width; ++j) {
                set_element(new, i, j, get_element(graph, i, j));
            }
        }
        for (std::size_t i = 0; i < graph->width; ++i) {
            set_element(new, graph->height, i, weights[i]);
            set_element(new, i, graph->height, weights[graph->height + i]);
        }
        set_element(new, graph->height, graph->height, weights[2*(graph->height)]);
        matrix_assignment(new, graph);
        matrix_free(new);*/
    }

    /**
     * @brief Creates a new graph by deleting a specified vertex and its incident edges.
     *
     * This function removes the vertex at the given index and all edges connected
     * to it, resulting in a new graph with one fewer vertex.
     *
     * @param remov The index of the vertex to remove.
     * @return A new `Graph` object with the specified vertex removed.
     * @throws GraphException::IncompatibleGraphRepresentation If the graph is not
     * represented by an adjacency matrix.
     * @throws GraphException::GraphError If the graph contains only one vertex
     * (cannot delete the last one).
     */
    Graph<T> delete_vertex(const std::size_t remov) const {
        if (representationType != GraphRepresentationType::adjacency_matrix)
            throw GraphException::IncompatibleGraphRepresentation("");
        if (Vertex_number() == 1) {
            throw GraphException::GraphError("Cannot delete only vertex!");
        }
        Matrix<T> temp (Matrix<T>::height-1, Matrix<T>::width-1);
        std::size_t abovey = 0;
        std::size_t abovex = 0;
        for (std::size_t i = 0; i < Matrix<T>::height; ++i) {
            if (i == remov) {
                abovex = 1;
                continue;
            }
            for (std::size_t j = 0; j < Matrix<T>::height; ++j) {
                if (j == remov) {
                    abovey = 1;
                    continue;
                }
                temp[i-abovex, j-abovey] = Matrix<T>::operator[](i,j);
            }
            abovey = 0;
        }
//        std::cout << "tempmatr" << '\n' << temp << '\n';
        Graph<T> temp_gr(temp, GraphRepresentationType::adjacency_matrix, directed);
        return temp_gr;
    }
};

#endif //QVMLBR_GRAPH_H
