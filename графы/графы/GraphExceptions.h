#pragma once

#include <exception>
#include <string>

class GraphException : public std::exception {
protected:
    std::string message;

public:
    explicit GraphException(const std::string& text) : message(text) {}

    const char* what() const noexcept override { return message.c_str(); }
};

class VertexNotFoundException : public GraphException {
public:
    explicit VertexNotFoundException(const std::string& text = "Vertex not found")
        : GraphException(text) {}
};

class EdgeNotFoundException : public GraphException {
public:
    explicit EdgeNotFoundException(const std::string& text = "Edge not found")
        : GraphException(text) {}
};

class DuplicateVertexException : public GraphException {
public:
    explicit DuplicateVertexException(const std::string& text = "Vertex already exists")
        : GraphException(text) {}
};

class DuplicateEdgeException : public GraphException {
public:
    explicit DuplicateEdgeException(const std::string& text = "Edge already exists")
        : GraphException(text) {}
};

class InvalidIteratorException : public GraphException {
public:
    explicit InvalidIteratorException(const std::string& text = "Iterator does not belong to this graph")
        : GraphException(text) {}
};
