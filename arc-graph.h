#include <vector>

#include "graph.h"

// Space: O(V+E)
class ArcGraph : public IGraph {
public:
	ArcGraph(int vertices);
	ArcGraph(const IGraph& g);

	void AddEdge(int from, int to) override; // O(1)
	int VerticesCount() const override; // O(1)
	std::vector<int> GetNextVertices(int vertex) const override; // O(E)
	std::vector<int> GetPrevVertices(int vertex) const override; // O(E)

private:
    int vertices_;
    std::vector<std::pair<int, int>> edges_;
};
