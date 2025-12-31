#include <queue>
#include <iostream>
#include <cassert>

#include "set-graph.h"

SetGraph::SetGraph(int vertices) {
	assert(vertices > 0);
    adjList_.resize(vertices);
    prevAdjList_.resize(vertices);
}

SetGraph::SetGraph(const IGraph& g) {
    int vertices = g.VerticesCount();
    adjList_.resize(vertices);
    prevAdjList_.resize(vertices);
    for (int from = 0; from < vertices; ++from) {
        std::vector<int> nextVertices = g.GetNextVertices(from);
        for (int to : nextVertices) {
            adjList_[from][to] = true;
        }
        std::vector<int> prevVertices = g.GetPrevVertices(from);
        for (int to : prevVertices) {
            prevAdjList_[from][to] = true;
        }
    }
}

void SetGraph::AddEdge(int from, int to) {
	assert(from >= 0 && from < adjList_.size());
	assert(to >= 0 && to < adjList_.size());
    adjList_[from][to] = true;
    prevAdjList_[to][from] = true;
}

int SetGraph::VerticesCount() const {
	return adjList_.size();
}

std::vector<int> SetGraph::GetNextVertices(int vertex) const {
	assert(vertex >= 0 && vertex < adjList_.size());
    std::vector<int> nextVertices;
    for (const auto& pair : adjList_[vertex]) {
        nextVertices.push_back(pair.first);
    }
    return nextVertices;
}

std::vector<int> SetGraph::GetPrevVertices(int vertex) const {
	assert(vertex >= 0 && vertex < adjList_.size());
    std::vector<int> prevVertices;
    for (const auto& pair : prevAdjList_[vertex]) {
        prevVertices.push_back(pair.first);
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
	IGraph* g = new SetGraph(7);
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
