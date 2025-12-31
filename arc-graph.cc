#include <queue>
#include <iostream>
#include <cassert>

#include "arc-graph.h"

ArcGraph::ArcGraph(int vertices) {
    vertices_ = vertices;
}

ArcGraph::ArcGraph(const IGraph& g) {
    vertices_ = g.VerticesCount();
    for (int from = 0; from < g.VerticesCount(); ++from) {
        std::vector<int> nextVertices = g.GetNextVertices(from);
        for (int to : nextVertices) {
            edges_.emplace_back(from, to);
        }
    }
}

void ArcGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < vertices_);
    assert(to >= 0 && to < vertices_);
    edges_.emplace_back(from, to);
}

int ArcGraph::VerticesCount() const {
    return vertices_;
}

std::vector<int> ArcGraph::GetNextVertices(int vertex) const {
	assert(vertex >= 0 && vertex < vertices_);
    std::vector<int> nextVertices;
    for (const auto& edge : edges_) {
        if (edge.first == vertex) {
            nextVertices.push_back(edge.second);
        }
    }
    return nextVertices;
}

std::vector<int> ArcGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_);
    std::vector<int> prevVertices;
    for (const auto& edge : edges_) {
        if (edge.second == vertex) {
            prevVertices.push_back(edge.first);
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
	IGraph* g = new ArcGraph(7);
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
