#include <queue>
#include <iostream>
#include <cassert>

#include "matrix-graph.h"

MatrixGraph::MatrixGraph(int vertexCount) {
	assert(vertexCount > 0);
    adjMatrix_.resize(vertexCount);
    for (int vertex = 0; vertex < vertexCount; ++vertex) {
        adjMatrix_[vertex].resize(vertexCount, false);
    }
}

MatrixGraph::MatrixGraph(const IGraph& g) {
    int vertices = g.VerticesCount();
    adjMatrix_.resize(vertices);
    for (int vertex = 0; vertex < vertices; ++vertex) {
        adjMatrix_[vertex].resize(vertices, false);
    }
    for (int from = 0; from < vertices; ++from) {
        std::vector<int> nextVertices = g.GetNextVertices(from);
        for (int to : nextVertices) {
            adjMatrix_[from][to] = true;
        }
    }
}

void MatrixGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < adjMatrix_.size());
    assert(to >= 0 && to < adjMatrix_.size());
    adjMatrix_[from][to] = true;
}

int MatrixGraph::VerticesCount() const {
	return adjMatrix_.size();
}

std::vector<int> MatrixGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < adjMatrix_.size());
    std::vector<int> nextVertices;
    for (int to = 0; to < adjMatrix_.size(); ++to) {
        if (adjMatrix_[vertex][to]) {
            nextVertices.push_back(to);
        }
    }
    return nextVertices;
}

std::vector<int> MatrixGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < adjMatrix_.size());
    std::vector<int> prevVertices;
    for (int from = 0; from < adjMatrix_.size(); ++from) {
        if (adjMatrix_[from][vertex]) {
            prevVertices.push_back(from);
        }
    }
    return prevVertices;
}

void BFS(const IGraph& graph, int vertex, void (*visit)(int)) {
	std::vector<bool> visited(graph.VerticesCount(), false);
	std::queue<int> bfsQ;
	bfsQ.push(vertex);
	visited[vertex] = true;
	while (!bfsQ.empty()) {
		int current = bfsQ.front();
		bfsQ.pop();
		visit(current);
		std::vector<int> adjList_ = graph.GetNextVertices(current);
		for (int adjVertex : adjList_) {
			if (!visited[adjVertex]) {
				bfsQ.push(adjVertex);
				visited[adjVertex] = true;
			}
		}
	}
}

int main() {
	IGraph* g = new MatrixGraph(7);
	g->AddEdge(0, 1);
	g->AddEdge(0, 3);
	g->AddEdge(0, 4);
	g->AddEdge(1, 2);
	g->AddEdge(1, 3);
	g->AddEdge(2, 5);
	g->AddEdge(3, 4);
	g->AddEdge(3, 5);
	g->AddEdge(3, 6);
	g->AddEdge(4, 6);
	g->AddEdge(6, 5);
	BFS(*g, 0, [](int vertex) {std::cout << vertex << ", ";});
    std::cout << std::endl;
	delete g;
}
