#include <vector>

#include "graph.h"

// Space: O(V+E)
class ListGraph : public IGraph {
public:
	ListGraph(int vertices);
	ListGraph(const IGraph& g);

	void AddEdge(int from, int to) override; // O(1)
	int VerticesCount() const override; // O(1)
	std::vector<int> GetNextVertices(int vertex) const override; // O(out-degree(vertex))
	std::vector<int> GetPrevVertices(int vertex) const override; // O(in-degree(vertex))

private:
	std::vector<std::vector<int>> adjList_;
	std::vector<std::vector<int>> prevAdjList_;
};
