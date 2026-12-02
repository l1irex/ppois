#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <list>
#include <ostream>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

#include "GraphExceptions.h"

// Вариант 2.1.6: ориентированный граф на списке смежности.
// Контейнер хранит только значения вершин и не раскрывает внутреннее
// представление наружу: доступ выполняется через итераторы и методы.
template <typename T>
class DirectedGraph {
public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    struct Edge {
        T from;
        T to;

        Edge(const T& fromValue, const T& toValue) : from(fromValue), to(toValue) {}
        Edge(T&& fromValue, T&& toValue)
            : from(std::move(fromValue)), to(std::move(toValue)) {}

        bool operator==(const Edge& other) const {
            return from == other.from && to == other.to;
        }

        bool operator!=(const Edge& other) const { return !(*this == other); }

        bool operator<(const Edge& other) const {
            return std::tie(from, to) < std::tie(other.from, other.to);
        }

        friend std::ostream& operator<<(std::ostream& out, const Edge& edge) {
            return out << edge.from << "->" << edge.to;
        }
    };

private:
    struct Node {
        size_type id = 0;
        T value;
        std::list<size_type> outEdges;
        std::list<size_type> inEdges;
        std::list<size_type> incidentEdges;

        Node(size_type idValue, const T& valueValue)
            : id(idValue), value(valueValue) {}

        Node(size_type idValue, T&& valueValue)
            : id(idValue), value(std::move(valueValue)) {}
    };

    struct EdgeRecord {
        size_type id = 0;
        size_type fromId = 0;
        size_type toId = 0;
        Edge edge;

        EdgeRecord(size_type idValue, size_type fromValue, size_type toValue,
                   const T& fromEdge, const T& toEdge)
            : id(idValue), fromId(fromValue), toId(toValue), edge(fromEdge, toEdge) {}

        EdgeRecord(size_type idValue, size_type fromValue, size_type toValue,
                   T&& fromEdge, T&& toEdge)
            : id(idValue), fromId(fromValue), toId(toValue),
              edge(std::move(fromEdge), std::move(toEdge)) {}
    };

public:
    template <bool IsConst>
    class VertexIteratorTemplate {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        VertexIteratorTemplate() = default;

        reference operator*() const { return iterator_->value; }
        pointer operator->() const { return &iterator_->value; }

        VertexIteratorTemplate& operator++() {
            ++iterator_;
            return *this;
        }

        VertexIteratorTemplate operator++(int) {
            VertexIteratorTemplate copy = *this;
            ++(*this);
            return copy;
        }

        VertexIteratorTemplate& operator--() {
            --iterator_;
            return *this;
        }

        VertexIteratorTemplate operator--(int) {
            VertexIteratorTemplate copy = *this;
            --(*this);
            return copy;
        }

        bool operator==(const VertexIteratorTemplate& other) const {
            return graph_ == other.graph_ && iterator_ == other.iterator_;
        }

        bool operator!=(const VertexIteratorTemplate& other) const {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst,
            const DirectedGraph<T>*, DirectedGraph<T>*>;
        using NodeIterator = std::conditional_t<IsConst,
            typename std::list<Node>::const_iterator,
            typename std::list<Node>::iterator>;

        VertexIteratorTemplate(GraphPointer graph, NodeIterator iterator)
            : graph_(graph), iterator_(iterator) {}

        GraphPointer graph_ = nullptr;
        NodeIterator iterator_{};

        friend class DirectedGraph<T>;
    };

    template <bool IsConst>
    class EdgeIteratorTemplate {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Edge;
        using difference_type = std::ptrdiff_t;
        using pointer = const Edge*;
        using reference = const Edge&;

        EdgeIteratorTemplate() = default;

        reference operator*() const { return iterator_->edge; }
        pointer operator->() const { return &iterator_->edge; }

        EdgeIteratorTemplate& operator++() {
            ++iterator_;
            return *this;
        }

        EdgeIteratorTemplate operator++(int) {
            EdgeIteratorTemplate copy = *this;
            ++(*this);
            return copy;
        }

        EdgeIteratorTemplate& operator--() {
            --iterator_;
            return *this;
        }

        EdgeIteratorTemplate operator--(int) {
            EdgeIteratorTemplate copy = *this;
            --(*this);
            return copy;
        }

        bool operator==(const EdgeIteratorTemplate& other) const {
            return graph_ == other.graph_ && iterator_ == other.iterator_;
        }

        bool operator!=(const EdgeIteratorTemplate& other) const {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst,
            const DirectedGraph<T>*, DirectedGraph<T>*>;
        using EdgeListIterator = std::conditional_t<IsConst,
            typename std::list<EdgeRecord>::const_iterator,
            typename std::list<EdgeRecord>::iterator>;

        EdgeIteratorTemplate(GraphPointer graph, EdgeListIterator iterator)
            : graph_(graph), iterator_(iterator) {}

        GraphPointer graph_ = nullptr;
        EdgeListIterator iterator_{};

        friend class DirectedGraph<T>;
    };

    template <bool IsConst>
    class IncidentEdgeIteratorTemplate {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = Edge;
        using difference_type = std::ptrdiff_t;
        using pointer = const Edge*;
        using reference = const Edge&;

        IncidentEdgeIteratorTemplate() = default;

        reference operator*() const { return graph_->edgeRecord(*iterator_).edge; }
        pointer operator->() const { return &graph_->edgeRecord(*iterator_).edge; }

        IncidentEdgeIteratorTemplate& operator++() {
            ++iterator_;
            return *this;
        }

        IncidentEdgeIteratorTemplate operator++(int) {
            IncidentEdgeIteratorTemplate copy = *this;
            ++(*this);
            return copy;
        }

        IncidentEdgeIteratorTemplate& operator--() {
            --iterator_;
            return *this;
        }

        IncidentEdgeIteratorTemplate operator--(int) {
            IncidentEdgeIteratorTemplate copy = *this;
            --(*this);
            return copy;
        }

        bool operator==(const IncidentEdgeIteratorTemplate& other) const {
            return graph_ == other.graph_ && vertexId_ == other.vertexId_ &&
                   iterator_ == other.iterator_;
        }

        bool operator!=(const IncidentEdgeIteratorTemplate& other) const {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst,
            const DirectedGraph<T>*, DirectedGraph<T>*>;
        using EdgeIdIterator = std::conditional_t<IsConst,
            typename std::list<size_type>::const_iterator,
            typename std::list<size_type>::iterator>;

        IncidentEdgeIteratorTemplate(GraphPointer graph, size_type vertexId,
                                     EdgeIdIterator iterator)
            : graph_(graph), vertexId_(vertexId), iterator_(iterator) {}

        GraphPointer graph_ = nullptr;
        size_type vertexId_ = 0;
        EdgeIdIterator iterator_{};

        friend class DirectedGraph<T>;
    };

    template <bool IsConst>
    class AdjacentVertexIteratorTemplate {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        AdjacentVertexIteratorTemplate() = default;

        reference operator*() const {
            const EdgeRecord& record = graph_->edgeRecord(*iterator_);
            return graph_->node(record.toId).value;
        }

        pointer operator->() const { return &(**this); }

        AdjacentVertexIteratorTemplate& operator++() {
            ++iterator_;
            return *this;
        }

        AdjacentVertexIteratorTemplate operator++(int) {
            AdjacentVertexIteratorTemplate copy = *this;
            ++(*this);
            return copy;
        }

        AdjacentVertexIteratorTemplate& operator--() {
            --iterator_;
            return *this;
        }

        AdjacentVertexIteratorTemplate operator--(int) {
            AdjacentVertexIteratorTemplate copy = *this;
            --(*this);
            return copy;
        }

        bool operator==(const AdjacentVertexIteratorTemplate& other) const {
            return graph_ == other.graph_ && vertexId_ == other.vertexId_ &&
                   iterator_ == other.iterator_;
        }

        bool operator!=(const AdjacentVertexIteratorTemplate& other) const {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst,
            const DirectedGraph<T>*, DirectedGraph<T>*>;
        using EdgeIdIterator = std::conditional_t<IsConst,
            typename std::list<size_type>::const_iterator,
            typename std::list<size_type>::iterator>;

        AdjacentVertexIteratorTemplate(GraphPointer graph, size_type vertexId,
                                       EdgeIdIterator iterator)
            : graph_(graph), vertexId_(vertexId), iterator_(iterator) {}

        GraphPointer graph_ = nullptr;
        size_type vertexId_ = 0;
        EdgeIdIterator iterator_{};

        friend class DirectedGraph<T>;
    };

    using VertexIterator = VertexIteratorTemplate<false>;
    using ConstVertexIterator = VertexIteratorTemplate<true>;
    using EdgeIterator = EdgeIteratorTemplate<false>;
    using ConstEdgeIterator = EdgeIteratorTemplate<true>;
    using IncidentEdgeIterator = IncidentEdgeIteratorTemplate<false>;
    using ConstIncidentEdgeIterator = IncidentEdgeIteratorTemplate<true>;
    using AdjacentVertexIterator = AdjacentVertexIteratorTemplate<false>;
    using ConstAdjacentVertexIterator = AdjacentVertexIteratorTemplate<true>;

    using iterator = VertexIterator;
    using const_iterator = ConstVertexIterator;

    using reverse_iterator = std::reverse_iterator<VertexIterator>;
    using const_reverse_iterator = std::reverse_iterator<ConstVertexIterator>;
    using edge_reverse_iterator = std::reverse_iterator<EdgeIterator>;
    using const_edge_reverse_iterator = std::reverse_iterator<ConstEdgeIterator>;
    using incident_edge_reverse_iterator = std::reverse_iterator<IncidentEdgeIterator>;
    using const_incident_edge_reverse_iterator =
        std::reverse_iterator<ConstIncidentEdgeIterator>;
    using adjacent_vertex_reverse_iterator =
        std::reverse_iterator<AdjacentVertexIterator>;
    using const_adjacent_vertex_reverse_iterator =
        std::reverse_iterator<ConstAdjacentVertexIterator>;

    DirectedGraph() = default;

    DirectedGraph(const DirectedGraph& other) {
        copyFrom(other);
    }

    DirectedGraph& operator=(const DirectedGraph& other) {
        if (this != &other) {
            DirectedGraph copy(other);
            swap(copy);
        }
        return *this;
    }

    ~DirectedGraph() = default;

    void swap(DirectedGraph& other) noexcept {
        using std::swap;
        swap(nodes_, other.nodes_);
        swap(edges_, other.edges_);
        swap(nodesById_, other.nodesById_);
        swap(edgesById_, other.edgesById_);
        swap(nextNodeId_, other.nextNodeId_);
        swap(nextEdgeId_, other.nextEdgeId_);
    }

    bool empty() const {
        return nodes_.empty() && edges_.empty();
    }

    size_type size() const { return nodes_.size(); }
    size_type vertex_count() const { return nodes_.size(); }
    size_type edge_count() const { return edges_.size(); }

    void clear() noexcept {
        nodesById_.clear();
        edgesById_.clear();
        edges_.clear();
        nodes_.clear();
        nextNodeId_ = 0;
        nextEdgeId_ = 0;
    }

    bool has_vertex(const T& value) const {
        return findVertexId(value) != kInvalidId;
    }

    bool has_edge(const T& from, const T& to) const {
        const size_type fromId = findVertexId(from);
        const size_type toId = findVertexId(to);
        if (fromId == kInvalidId || toId == kInvalidId) {
            return false;
        }
        return findEdgeId(fromId, toId) != kInvalidId;
    }

    size_type out_degree(const T& value) const {
        return nodeByValue(value).outEdges.size();
    }

    size_type in_degree(const T& value) const {
        return nodeByValue(value).inEdges.size();
    }

    size_type degree(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return vertex.outEdges.size() + vertex.inEdges.size();
    }

    size_type degree_of_edge(const Edge& edge) const {
        return out_degree(edge.from) + in_degree(edge.to);
    }

    size_type edge_degree(const Edge& edge) const {
        return degree_of_edge(edge);
    }

    void add_vertex(const T& value) {
        if (findVertexId(value) != kInvalidId) {
            throw DuplicateVertexException();
        }
        const size_type id = nextNodeId_++;
        nodes_.emplace_back(id, value);
        nodesById_[id] = std::prev(nodes_.end());
    }

    void add_vertex(T&& value) {
        if (findVertexId(value) != kInvalidId) {
            throw DuplicateVertexException();
        }
        const size_type id = nextNodeId_++;
        nodes_.emplace_back(id, std::move(value));
        nodesById_[id] = std::prev(nodes_.end());
    }

    void add_edge(const T& from, const T& to) {
        const size_type fromId = requireVertexId(from);
        const size_type toId = requireVertexId(to);
        if (findEdgeId(fromId, toId) != kInvalidId) {
            throw DuplicateEdgeException();
        }

        const size_type id = nextEdgeId_++;
        edges_.emplace_back(id, fromId, toId, from, to);
        edgesById_[id] = std::prev(edges_.end());

        Node& fromNode = node(fromId);
        Node& toNode = node(toId);
        fromNode.outEdges.push_back(id);
        toNode.inEdges.push_back(id);
        fromNode.incidentEdges.push_back(id);
        if (fromId != toId) {
            toNode.incidentEdges.push_back(id);
        }
    }

    void remove_vertex(const T& value) {
        const size_type id = requireVertexId(value);
        erase_vertex(VertexIterator(this, nodesById_.at(id)));
    }

    void remove_edge(const T& from, const T& to) {
        const size_type fromId = requireVertexId(from);
        const size_type toId = requireVertexId(to);
        const size_type id = findEdgeId(fromId, toId);
        if (id == kInvalidId) {
            throw EdgeNotFoundException();
        }
        removeEdgeById(id);
    }

    VertexIterator erase_vertex(VertexIterator position) {
        if (position.graph_ != this || position.iterator_ == nodes_.end()) {
            throw InvalidIteratorException();
        }

        const size_type nodeId = position.iterator_->id;
        std::list<size_type> incident = position.iterator_->incidentEdges;
        for (size_type edgeId : incident) {
            if (edgesById_.find(edgeId) != edgesById_.end()) {
                removeEdgeById(edgeId);
            }
        }

        auto nodeIterator = nodesById_.at(nodeId);
        auto next = nodeIterator;
        ++next;
        nodes_.erase(nodeIterator);
        nodesById_.erase(nodeId);
        return VertexIterator(this, next);
    }

    EdgeIterator erase_edge(EdgeIterator position) {
        if (position.graph_ != this || position.iterator_ == edges_.end()) {
            throw InvalidIteratorException();
        }

        auto next = position.iterator_;
        ++next;
        const size_type edgeId = position.iterator_->id;
        removeEdgeById(edgeId);
        return EdgeIterator(this, next);
    }

    VertexIterator find_vertex(const T& value) {
        for (auto it = nodes_.begin(); it != nodes_.end(); ++it) {
            if (it->value == value) {
                return VertexIterator(this, it);
            }
        }
        return end();
    }

    ConstVertexIterator find_vertex(const T& value) const {
        for (auto it = nodes_.begin(); it != nodes_.end(); ++it) {
            if (it->value == value) {
                return ConstVertexIterator(this, it);
            }
        }
        return cend();
    }

    EdgeIterator find_edge(const T& from, const T& to) {
        const size_type fromId = findVertexId(from);
        const size_type toId = findVertexId(to);
        if (fromId == kInvalidId || toId == kInvalidId) {
            return edges_end();
        }

        for (auto it = edges_.begin(); it != edges_.end(); ++it) {
            if (it->fromId == fromId && it->toId == toId) {
                return EdgeIterator(this, it);
            }
        }
        return edges_end();
    }

    ConstEdgeIterator find_edge(const T& from, const T& to) const {
        const size_type fromId = findVertexId(from);
        const size_type toId = findVertexId(to);
        if (fromId == kInvalidId || toId == kInvalidId) {
            return edges_cend();
        }

        for (auto it = edges_.begin(); it != edges_.end(); ++it) {
            if (it->fromId == fromId && it->toId == toId) {
                return ConstEdgeIterator(this, it);
            }
        }
        return edges_cend();
    }

    const T& vertex_value(const T& value) const {
        return nodeByValue(value).value;
    }

    Edge edge_values(const T& from, const T& to) const {
        const size_type fromId = requireVertexId(from);
        const size_type toId = requireVertexId(to);
        const size_type id = findEdgeId(fromId, toId);
        if (id == kInvalidId) {
            throw EdgeNotFoundException();
        }
        return edgeRecord(id).edge;
    }

    VertexIterator begin() { return VertexIterator(this, nodes_.begin()); }
    VertexIterator end() { return VertexIterator(this, nodes_.end()); }
    ConstVertexIterator begin() const { return ConstVertexIterator(this, nodes_.begin()); }
    ConstVertexIterator end() const { return ConstVertexIterator(this, nodes_.end()); }
    ConstVertexIterator cbegin() const { return ConstVertexIterator(this, nodes_.cbegin()); }
    ConstVertexIterator cend() const { return ConstVertexIterator(this, nodes_.cend()); }

    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
    const_reverse_iterator crbegin() const { return const_reverse_iterator(cend()); }
    const_reverse_iterator crend() const { return const_reverse_iterator(cbegin()); }

    EdgeIterator edges_begin() { return EdgeIterator(this, edges_.begin()); }
    EdgeIterator edges_end() { return EdgeIterator(this, edges_.end()); }
    ConstEdgeIterator edges_begin() const { return ConstEdgeIterator(this, edges_.begin()); }
    ConstEdgeIterator edges_end() const { return ConstEdgeIterator(this, edges_.end()); }
    ConstEdgeIterator edges_cbegin() const { return ConstEdgeIterator(this, edges_.cbegin()); }
    ConstEdgeIterator edges_cend() const { return ConstEdgeIterator(this, edges_.cend()); }

    edge_reverse_iterator edges_rbegin() { return edge_reverse_iterator(edges_end()); }
    edge_reverse_iterator edges_rend() { return edge_reverse_iterator(edges_begin()); }
    const_edge_reverse_iterator edges_rbegin() const {
        return const_edge_reverse_iterator(edges_end());
    }
    const_edge_reverse_iterator edges_rend() const {
        return const_edge_reverse_iterator(edges_begin());
    }
    const_edge_reverse_iterator edges_crbegin() const {
        return const_edge_reverse_iterator(edges_cend());
    }
    const_edge_reverse_iterator edges_crend() const {
        return const_edge_reverse_iterator(edges_cbegin());
    }

    IncidentEdgeIterator incident_edges_begin(const T& value) {
        Node& vertex = nodeByValue(value);
        return IncidentEdgeIterator(this, vertex.id, vertex.incidentEdges.begin());
    }

    IncidentEdgeIterator incident_edges_end(const T& value) {
        Node& vertex = nodeByValue(value);
        return IncidentEdgeIterator(this, vertex.id, vertex.incidentEdges.end());
    }

    ConstIncidentEdgeIterator incident_edges_begin(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstIncidentEdgeIterator(this, vertex.id, vertex.incidentEdges.begin());
    }

    ConstIncidentEdgeIterator incident_edges_end(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstIncidentEdgeIterator(this, vertex.id, vertex.incidentEdges.end());
    }

    ConstIncidentEdgeIterator incident_edges_cbegin(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstIncidentEdgeIterator(this, vertex.id, vertex.incidentEdges.cbegin());
    }

    ConstIncidentEdgeIterator incident_edges_cend(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstIncidentEdgeIterator(this, vertex.id, vertex.incidentEdges.cend());
    }

    incident_edge_reverse_iterator incident_edges_rbegin(const T& value) {
        return incident_edge_reverse_iterator(incident_edges_end(value));
    }

    incident_edge_reverse_iterator incident_edges_rend(const T& value) {
        return incident_edge_reverse_iterator(incident_edges_begin(value));
    }

    const_incident_edge_reverse_iterator incident_edges_rbegin(const T& value) const {
        return const_incident_edge_reverse_iterator(incident_edges_end(value));
    }

    const_incident_edge_reverse_iterator incident_edges_rend(const T& value) const {
        return const_incident_edge_reverse_iterator(incident_edges_begin(value));
    }

    const_incident_edge_reverse_iterator incident_edges_crbegin(const T& value) const {
        return const_incident_edge_reverse_iterator(incident_edges_cend(value));
    }

    const_incident_edge_reverse_iterator incident_edges_crend(const T& value) const {
        return const_incident_edge_reverse_iterator(incident_edges_cbegin(value));
    }

    AdjacentVertexIterator adjacent_vertices_begin(const T& value) {
        Node& vertex = nodeByValue(value);
        return AdjacentVertexIterator(this, vertex.id, vertex.outEdges.begin());
    }

    AdjacentVertexIterator adjacent_vertices_end(const T& value) {
        Node& vertex = nodeByValue(value);
        return AdjacentVertexIterator(this, vertex.id, vertex.outEdges.end());
    }

    ConstAdjacentVertexIterator adjacent_vertices_begin(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstAdjacentVertexIterator(this, vertex.id, vertex.outEdges.begin());
    }

    ConstAdjacentVertexIterator adjacent_vertices_end(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstAdjacentVertexIterator(this, vertex.id, vertex.outEdges.end());
    }

    ConstAdjacentVertexIterator adjacent_vertices_cbegin(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstAdjacentVertexIterator(this, vertex.id, vertex.outEdges.cbegin());
    }

    ConstAdjacentVertexIterator adjacent_vertices_cend(const T& value) const {
        const Node& vertex = nodeByValue(value);
        return ConstAdjacentVertexIterator(this, vertex.id, vertex.outEdges.cend());
    }

    adjacent_vertex_reverse_iterator adjacent_vertices_rbegin(const T& value) {
        return adjacent_vertex_reverse_iterator(adjacent_vertices_end(value));
    }

    adjacent_vertex_reverse_iterator adjacent_vertices_rend(const T& value) {
        return adjacent_vertex_reverse_iterator(adjacent_vertices_begin(value));
    }

    const_adjacent_vertex_reverse_iterator adjacent_vertices_rbegin(const T& value) const {
        return const_adjacent_vertex_reverse_iterator(adjacent_vertices_end(value));
    }

    const_adjacent_vertex_reverse_iterator adjacent_vertices_rend(const T& value) const {
        return const_adjacent_vertex_reverse_iterator(adjacent_vertices_begin(value));
    }

    const_adjacent_vertex_reverse_iterator adjacent_vertices_crbegin(const T& value) const {
        return const_adjacent_vertex_reverse_iterator(adjacent_vertices_cend(value));
    }

    const_adjacent_vertex_reverse_iterator adjacent_vertices_crend(const T& value) const {
        return const_adjacent_vertex_reverse_iterator(adjacent_vertices_cbegin(value));
    }

    bool operator==(const DirectedGraph& other) const {
        if (nodes_.size() != other.nodes_.size() ||
            edges_.size() != other.edges_.size()) {
            return false;
        }

        for (const Node& vertex : nodes_) {
            if (!other.has_vertex(vertex.value)) {
                return false;
            }
        }

        for (const EdgeRecord& record : edges_) {
            if (!other.has_edge(record.edge.from, record.edge.to)) {
                return false;
            }
        }

        return true;
    }

    bool operator!=(const DirectedGraph& other) const {
        return !(*this == other);
    }

    bool operator<(const DirectedGraph& other) const {
        std::vector<T> leftVertices;
        std::vector<T> rightVertices;
        leftVertices.reserve(nodes_.size());
        rightVertices.reserve(other.nodes_.size());
        for (const Node& vertex : nodes_) {
            leftVertices.push_back(vertex.value);
        }
        for (const Node& vertex : other.nodes_) {
            rightVertices.push_back(vertex.value);
        }
        std::sort(leftVertices.begin(), leftVertices.end());
        std::sort(rightVertices.begin(), rightVertices.end());
        if (leftVertices != rightVertices) {
            return leftVertices < rightVertices;
        }

        std::vector<Edge> leftEdges;
        std::vector<Edge> rightEdges;
        leftEdges.reserve(edges_.size());
        rightEdges.reserve(other.edges_.size());
        for (const EdgeRecord& record : edges_) {
            leftEdges.push_back(record.edge);
        }
        for (const EdgeRecord& record : other.edges_) {
            rightEdges.push_back(record.edge);
        }
        std::sort(leftEdges.begin(), leftEdges.end());
        std::sort(rightEdges.begin(), rightEdges.end());
        return leftEdges < rightEdges;
    }

    bool operator>(const DirectedGraph& other) const { return other < *this; }

    bool operator<=(const DirectedGraph& other) const { return !(other < *this); }

    bool operator>=(const DirectedGraph& other) const { return !(*this < other); }

private:
    static constexpr size_type kInvalidId = (std::numeric_limits<size_type>::max)();

    std::list<Node> nodes_;
    std::list<EdgeRecord> edges_;
    std::unordered_map<size_type, typename std::list<Node>::iterator> nodesById_;
    std::unordered_map<size_type, typename std::list<EdgeRecord>::iterator> edgesById_;
    size_type nextNodeId_ = 0;
    size_type nextEdgeId_ = 0;

    void copyFrom(const DirectedGraph& other) {
        for (const Node& vertex : other.nodes_) {
            nodes_.push_back(vertex);
            nodesById_[vertex.id] = std::prev(nodes_.end());
        }
        for (const EdgeRecord& record : other.edges_) {
            edges_.push_back(record);
            edgesById_[record.id] = std::prev(edges_.end());
        }
        nextNodeId_ = other.nextNodeId_;
        nextEdgeId_ = other.nextEdgeId_;
    }

    Node& node(size_type id) { return *nodesById_.at(id); }
    const Node& node(size_type id) const { return *nodesById_.at(id); }

    EdgeRecord& edgeRecord(size_type id) { return *edgesById_.at(id); }
    const EdgeRecord& edgeRecord(size_type id) const { return *edgesById_.at(id); }

    Node& nodeByValue(const T& value) {
        const size_type id = findVertexId(value);
        if (id == kInvalidId) {
            throw VertexNotFoundException();
        }
        return node(id);
    }

    const Node& nodeByValue(const T& value) const {
        const size_type id = findVertexId(value);
        if (id == kInvalidId) {
            throw VertexNotFoundException();
        }
        return node(id);
    }

    size_type findVertexId(const T& value) const {
        for (const Node& vertex : nodes_) {
            if (vertex.value == value) {
                return vertex.id;
            }
        }
        return kInvalidId;
    }

    size_type findEdgeId(size_type fromId, size_type toId) const {
        for (const EdgeRecord& record : edges_) {
            if (record.fromId == fromId && record.toId == toId) {
                return record.id;
            }
        }
        return kInvalidId;
    }

    size_type requireVertexId(const T& value) const {
        const size_type id = findVertexId(value);
        if (id == kInvalidId) {
            throw VertexNotFoundException();
        }
        return id;
    }

    static bool eraseId(std::list<size_type>& ids, size_type id) {
        for (auto it = ids.begin(); it != ids.end(); ++it) {
            if (*it == id) {
                ids.erase(it);
                return true;
            }
        }
        return false;
    }

    void removeEdgeById(size_type id) {
        auto mapIterator = edgesById_.find(id);
        if (mapIterator == edgesById_.end()) {
            throw EdgeNotFoundException();
        }

        auto edgeIterator = mapIterator->second;
        const size_type fromId = edgeIterator->fromId;
        const size_type toId = edgeIterator->toId;
        Node& fromNode = node(fromId);
        Node& toNode = node(toId);

        eraseId(fromNode.outEdges, id);
        eraseId(toNode.inEdges, id);
        eraseId(fromNode.incidentEdges, id);
        if (fromId != toId) {
            eraseId(toNode.incidentEdges, id);
        }

        edges_.erase(edgeIterator);
        edgesById_.erase(mapIterator);
    }
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const DirectedGraph<T>& graph) {
    out << "Graph{vertices=[";
    bool first = true;
    std::for_each(graph.cbegin(), graph.cend(), [&out, &first](const T& value) {
        if (!first) {
            out << ", ";
        }
        first = false;
        out << value;
    });
    out << "], edges=[";
    first = true;
    std::for_each(graph.edges_cbegin(), graph.edges_cend(),
        [&out, &first](const auto& edge) {
            if (!first) {
                out << ", ";
            }
            first = false;
            out << edge;
        });
    out << "]}";
    return out;
}
