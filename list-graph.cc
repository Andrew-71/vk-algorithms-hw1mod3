#include <queue>
#include <iostream>
#include <cassert>

#include "list-graph.h"

ListGraph::ListGraph(int vertices) {
	assert(vertices > 0);
	adjList_.resize(vertices);
	prevAdjList_.resize(vertices);
}

ListGraph::ListGraph(const IGraph& g) {
	adjList_.resize(g.VerticesCount());
	prevAdjList_.resize(g.VerticesCount());
	for (int vertex = 0; vertex < g.VerticesCount(); ++vertex) {
		adjList_[vertex] = g.GetNextVertices(vertex);
		prevAdjList_[vertex] = g.GetPrevVertices(vertex);
	}
}

void ListGraph::AddEdge(int from, int to) {
	assert(from >= 0 && from < adjList_.size());
	assert(to >= 0 && to < adjList_.size());
	adjList_[from].push_back(to);
	prevAdjList_[to].push_back(from);
}

int ListGraph::VerticesCount() const {
	return adjList_.size();
}

std::vector<int> ListGraph::GetNextVertices(int vertex) const {
	assert(vertex >= 0 && vertex < adjList_.size());
	return adjList_[vertex];
}

std::vector<int> ListGraph::GetPrevVertices(int vertex) const {
	assert(vertex >= 0 && vertex < adjList_.size());
	return prevAdjList_[vertex];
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
	IGraph* g = new ListGraph(7);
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
