#include <map>
#include <vector>

#include "graph.h"

// Space: O(V+E)
class SetGraph : public IGraph {
public:
	SetGraph(int vertices);
	SetGraph(const IGraph& g);

	void AddEdge(int from, int to) override; // O(log(in-degree(to)*out-degree(from)))
	int VerticesCount() const override; // O(1)
	std::vector<int> GetNextVertices(int vertex) const override; // O(out-degree(vertex))
	std::vector<int> GetPrevVertices(int vertex) const override; // O(in-degree(vertex))

private:
    std::vector<std::map<int, bool>> adjList_;
    std::vector<std::map<int, bool>> prevAdjList_;
};
