#include <vector>

#include "graph.h"

// Space: O(V^2)
class MatrixGraph : public IGraph {
public:
	MatrixGraph(int vertices);
	MatrixGraph(const IGraph& g);

	void AddEdge(int from, int to) override; // O(1)
	int VerticesCount() const override; // O(1)
	std::vector<int> GetNextVertices(int vertex) const override; // O(V)
	std::vector<int> GetPrevVertices(int vertex) const override; // O(V)

private:
    std::vector<std::vector<bool>> adjMatrix_;
};
