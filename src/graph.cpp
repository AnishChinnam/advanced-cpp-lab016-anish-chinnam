#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.try_emplace(vertex).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (containsEdge(from, to)) return false;
    addVertex(from);
    addVertex(to);
    return adjacency_.at(from).emplace(to, weight).second;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!adjacency_.erase(vertex)) return false;
    for (auto& entry : adjacency_) entry.second.erase(vertex);
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    auto row = adjacency_.find(from);
    return row != adjacency_.end() && row->second.erase(to) != 0;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    const auto row = adjacency_.find(from);
    return row != adjacency_.end() && row->second.find(to) != row->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> result;
    const auto row = adjacency_.find(vertex);
    if (row == adjacency_.end()) return result;
    result.reserve(row->second.size());
    for (const auto& entry : row->second) result.push_back(entry.first);
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    const auto row = adjacency_.find(from);
    if (row == adjacency_.end()) return 0;
    const auto edge = row->second.find(to);
    return edge == row->second.end() ? 0 : edge->second;
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    std::size_t count = 0;
    for (const auto& entry : adjacency_) count += entry.second.count(vertex);
    return count;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    const auto row = adjacency_.find(vertex);
    return row == adjacency_.end() ? 0 : row->second.size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start)) return {};
    std::vector<Vertex> order;
    std::queue<Vertex> pending;
    std::unordered_set<Vertex> seen{start};
    pending.push(start);
    while (!pending.empty()) {
        Vertex vertex = pending.front();
        pending.pop();
        order.push_back(vertex);
        for (const auto& next : neighbors(vertex)) {
            if (seen.insert(next).second) pending.push(next);
        }
    }
    return order;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) return {};
    std::vector<Vertex> order;
    std::vector<Vertex> pending{start};
    std::unordered_set<Vertex> seen;
    while (!pending.empty()) {
        Vertex vertex = pending.back();
        pending.pop_back();
        if (!seen.insert(vertex).second) continue;
        order.push_back(vertex);
        const auto adjacent = neighbors(vertex);
        pending.insert(pending.end(), adjacent.rbegin(), adjacent.rend());
    }
    return order;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(to)) return false;
    const auto reached = bfs(from);
    return std::find(reached.begin(), reached.end(), to) != reached.end();
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) return {};
    const auto links = edges();
    std::unordered_map<Vertex, long long> distance{{from, 0}};
    std::unordered_map<Vertex, Vertex> parent;
    for (std::size_t pass = 1; pass < vertexCount(); ++pass) {
        bool changed = false;
        for (const auto& [u, v] : links) {
            const auto start = distance.find(u);
            if (start == distance.end()) continue;
            const auto cost = start->second + weight(u, v);
            const auto current = distance.find(v);
            if (current == distance.end() || cost < current->second) {
                distance[v] = cost;
                parent[v] = u;
                changed = true;
            }
        }
        if (!changed) break;
    }
    if (distance.find(to) == distance.end()) return {};
    std::queue<Vertex> affected;
    std::unordered_set<Vertex> seen;
    for (const auto& [u, v] : links) {
        const auto start = distance.find(u);
        if (start != distance.end() && start->second + weight(u, v) < distance.at(v)
            && seen.insert(v).second) affected.push(v);
    }
    while (!affected.empty()) {
        Vertex current = affected.front();
        affected.pop();
        if (current == to) return {};
        for (const auto& next : neighbors(current)) {
            if (seen.insert(next).second) affected.push(next);
        }
    }
    std::vector<Vertex> route;
    for (Vertex current = to; current != from; current = parent.at(current)) {
        route.push_back(current);
    }
    route.push_back(from);
    std::reverse(route.begin(), route.end());
    return route;
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    const auto order = topologicalOrder();
    const auto reversed = transpose();
    std::unordered_map<Vertex, bool> visited;
    std::vector<std::vector<Vertex>> components;
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        if (!visited[*it]) components.push_back(reversed.dfsVisit(*it, visited));
    }
    return components;
}

bool Graph::isStronglyConnected() const {
    return stronglyConnectedComponents().size() == 1;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    if (visited[vertex]) return {};
    std::vector<Vertex> component;
    std::vector<Vertex> pending{vertex};
    while (!pending.empty()) {
        Vertex current = pending.back();
        pending.pop_back();
        if (visited[current]) continue;
        visited[current] = true;
        component.push_back(current);
        for (const auto& edge : adjacency_.at(current)) {
            if (!visited[edge.first]) pending.push_back(edge.first);
        }
    }
    return component;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    // Kosaraju uses DFS finish order, which exists even in graphs with cycles.
    std::unordered_set<Vertex> seen;
    std::vector<Vertex> order;
    using Iterator = AdjList::mapped_type::const_iterator;
    for (const auto& [vertex, adjacent] : adjacency_) {
        if (!seen.insert(vertex).second) continue;
        std::vector<std::pair<Vertex, Iterator>> pending{{vertex, adjacent.begin()}};
        while (!pending.empty()) {
            auto& [current, edge] = pending.back();
            if (edge == adjacency_.at(current).end()) {
                order.push_back(current);
                pending.pop_back();
                continue;
            }
            const Vertex next = (edge++)->first;
            if (seen.insert(next).second) {
                pending.emplace_back(next, adjacency_.at(next).begin());
            }
        }
    }
    return order;
}

Graph Graph::transpose() const {
    Graph reversed;
    for (const auto& entry : adjacency_) reversed.addVertex(entry.first);
    for (const auto& [from, adjacent] : adjacency_) {
        for (const auto& [to, edgeWeight] : adjacent) {
            reversed.addEdge(to, from, edgeWeight);
        }
    }
    return reversed;
}
