#include "pch.h"
#include "CppUnitTest.h"

#include <sstream>
#include <string>
#include <vector>

#include "City.h"
#include "DirectedGraph.h"
#include "GraphExceptions.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace GraphCppUnitTests
{
    template <typename Exception, typename Func>
    void ExpectExceptionWithMessage(Func func, const std::string& expectedMessage)
    {
        bool caught = false;
        try {
            func();
        }
        catch (const Exception& ex) {
            caught = true;
            Assert::AreEqual(expectedMessage, std::string(ex.what()));
        }
        Assert::IsTrue(caught, L"Expected exception was not thrown");
    }

    template <typename Value>
    std::string ToString(const Value& value)
    {
        std::ostringstream stream;
        stream << value;
        return stream.str();
    }

    template <typename Iterator>
    std::vector<std::string> CollectStrings(Iterator begin, Iterator end)
    {
        std::vector<std::string> values;
        for (Iterator it = begin; it != end; ++it) {
            std::ostringstream stream;
            stream << *it;
            values.push_back(stream.str());
        }
        return values;
    }

    DirectedGraph<std::string> MakeSampleGraph()
    {
        DirectedGraph<std::string> graph;
        graph.add_vertex("A");
        graph.add_vertex("B");
        graph.add_vertex("C");
        graph.add_vertex("D");
        graph.add_edge("A", "B");
        graph.add_edge("A", "C");
        graph.add_edge("B", "D");
        graph.add_edge("C", "D");
        graph.add_edge("D", "A");
        return graph;
    }

    TEST_CLASS(BasicContainerTests)
    {
    public:
        TEST_METHOD(DefaultConstructorCreatesEmptyGraph)
        {
            DirectedGraph<int> graph;
            Assert::IsTrue(graph.empty());
            Assert::IsTrue(graph.vertex_count() == 0);
            Assert::IsTrue(graph.edge_count() == 0);
            Assert::IsTrue(graph.size() == 0);
            Assert::IsTrue(graph.begin() == graph.end());
            Assert::IsTrue(graph.edges_begin() == graph.edges_end());
        }

        TEST_METHOD(AddsVerticesAndReportsPresence)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("Minsk");
            graph.add_vertex("Brest");

            Assert::IsFalse(graph.empty());
            Assert::IsTrue(graph.vertex_count() == 2);
            Assert::IsTrue(graph.has_vertex("Minsk"));
            Assert::IsTrue(graph.has_vertex("Brest"));
            Assert::IsFalse(graph.has_vertex("Gomel"));
        }

        TEST_METHOD(ThrowsOnDuplicateVertex)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            Assert::ExpectException<DuplicateVertexException>([&graph]() {
                graph.add_vertex("A");
            });
            ExpectExceptionWithMessage<DuplicateVertexException>([&graph]() {
                graph.add_vertex("A");
            }, "Vertex already exists");
        }

        TEST_METHOD(AddsEdgesAndReportsPresence)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_vertex("C");
            graph.add_edge("A", "B");
            graph.add_edge("B", "C");

            Assert::IsTrue(graph.edge_count() == 2);
            Assert::IsTrue(graph.has_edge("A", "B"));
            Assert::IsTrue(graph.has_edge("B", "C"));
            Assert::IsFalse(graph.has_edge("A", "C"));
            Assert::IsFalse(graph.has_edge("B", "A"));
            Assert::IsFalse(graph.has_edge("A", "Missing"));
        }

        TEST_METHOD(ThrowsOnDuplicateEdge)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_edge("A", "B");
            Assert::ExpectException<DuplicateEdgeException>([&graph]() {
                graph.add_edge("A", "B");
            });
        }

        TEST_METHOD(ThrowsWhenAddingEdgeWithMissingVertex)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            Assert::ExpectException<VertexNotFoundException>([&graph]() {
                graph.add_edge("A", "B");
            });
            Assert::ExpectException<VertexNotFoundException>([&graph]() {
                graph.add_edge("B", "A");
            });
        }

        TEST_METHOD(ComputesDegrees)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();

            Assert::IsTrue(graph.out_degree("A") == 2);
            Assert::IsTrue(graph.in_degree("A") == 1);
            Assert::IsTrue(graph.degree("A") == 3);
            Assert::IsTrue(graph.out_degree("D") == 1);
            Assert::IsTrue(graph.in_degree("D") == 2);
            Assert::IsTrue(graph.degree("D") == 3);
        }

        TEST_METHOD(HandlesSelfLoopDegreesAndIncidentEdges)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_edge("A", "A");

            Assert::IsTrue(graph.edge_count() == 1);
            Assert::IsTrue(graph.out_degree("A") == 1);
            Assert::IsTrue(graph.in_degree("A") == 1);
            Assert::IsTrue(graph.degree("A") == 2);
            Assert::IsTrue(graph.has_edge("A", "A"));

            const auto incident = CollectStrings(
                graph.incident_edges_cbegin("A"), graph.incident_edges_cend("A"));
            Assert::IsTrue(incident.size() == 1);
            Assert::AreEqual(std::string("A->A"), incident[0]);

            const auto adjacent = CollectStrings(
                graph.adjacent_vertices_cbegin("A"), graph.adjacent_vertices_cend("A"));
            Assert::IsTrue(adjacent.size() == 1);
            Assert::AreEqual(std::string("A"), adjacent[0]);
        }

        TEST_METHOD(ComputesEdgeDegree)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();
            const auto edge = graph.edge_values("A", "B");
            Assert::IsTrue(graph.edge_degree(edge) ==
                graph.out_degree("A") + graph.in_degree("B"));
            Assert::IsTrue(graph.degree_of_edge(edge) == graph.edge_degree(edge));
        }

        TEST_METHOD(ClearRemovesEverythingAndAllowsReuse)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            graph.clear();
            Assert::IsTrue(graph.empty());
            Assert::IsTrue(graph.vertex_count() == 0);
            Assert::IsTrue(graph.edge_count() == 0);
            Assert::IsTrue(graph.begin() == graph.end());

            graph.add_vertex("A");
            Assert::IsTrue(graph.has_vertex("A"));
            Assert::IsFalse(graph.empty());
        }
    };

    TEST_CLASS(ModificationTests)
    {
    public:
        TEST_METHOD(RemovesVertexByValueAndIncidentEdges)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            graph.remove_vertex("A");

            Assert::IsFalse(graph.has_vertex("A"));
            Assert::IsTrue(graph.vertex_count() == 3);
            Assert::IsFalse(graph.has_edge("A", "B"));
            Assert::IsFalse(graph.has_edge("A", "C"));
            Assert::IsFalse(graph.has_edge("D", "A"));
            Assert::IsTrue(graph.has_edge("B", "D"));
            Assert::IsTrue(graph.has_edge("C", "D"));
        }

        TEST_METHOD(ThrowsWhenRemovingMissingVertex)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            Assert::ExpectException<VertexNotFoundException>([&graph]() {
                graph.remove_vertex("Z");
            });
        }

        TEST_METHOD(RemovesEdgeByValue)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            graph.remove_edge("A", "B");

            Assert::IsFalse(graph.has_edge("A", "B"));
            Assert::IsTrue(graph.edge_count() == 4);
            Assert::IsTrue(graph.out_degree("A") == 1);
            Assert::IsTrue(graph.in_degree("B") == 0);
        }

        TEST_METHOD(ThrowsWhenRemovingMissingEdge)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            Assert::ExpectException<EdgeNotFoundException>([&graph]() {
                graph.remove_edge("B", "A");
            });
            Assert::ExpectException<VertexNotFoundException>([&graph]() {
                graph.remove_edge("Z", "A");
            });
        }

        TEST_METHOD(ErasesVertexByIteratorAndReturnsNext)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_vertex("C");
            graph.add_edge("A", "B");
            graph.add_edge("B", "C");

            const auto next = graph.erase_vertex(graph.begin());
            Assert::AreEqual(std::string("B"), *next);
            Assert::IsFalse(graph.has_vertex("A"));
            Assert::IsTrue(graph.vertex_count() == 2);
            Assert::IsFalse(graph.has_edge("A", "B"));
            Assert::IsTrue(graph.has_edge("B", "C"));
        }

        TEST_METHOD(ErasesLastVertexAndReturnsEnd)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            const auto next = graph.erase_vertex(graph.begin());
            Assert::IsTrue(next == graph.end());
            Assert::IsTrue(graph.empty());
        }

        TEST_METHOD(ErasesEdgeByIteratorAndReturnsNext)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_vertex("C");
            graph.add_edge("A", "B");
            graph.add_edge("B", "C");

            const auto next = graph.erase_edge(graph.edges_begin());
            Assert::AreEqual(std::string("B->C"), ToString(*next));
            Assert::IsTrue(graph.edge_count() == 1);
            Assert::IsFalse(graph.has_edge("A", "B"));
        }

        TEST_METHOD(ErasesLastEdgeAndReturnsEnd)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_edge("A", "B");

            const auto next = graph.erase_edge(graph.edges_begin());
            Assert::IsTrue(next == graph.edges_end());
            Assert::IsTrue(graph.edge_count() == 0);
        }

        TEST_METHOD(RejectsInvalidVertexIterators)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            DirectedGraph<std::string> other;
            other.add_vertex("X");

            Assert::ExpectException<InvalidIteratorException>([&graph]() {
                graph.erase_vertex(graph.end());
            });
            Assert::ExpectException<InvalidIteratorException>([&graph, &other]() {
                graph.erase_vertex(other.begin());
            });
        }

        TEST_METHOD(RejectsInvalidEdgeIterators)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_edge("A", "B");
            DirectedGraph<std::string> other;
            other.add_vertex("X");
            other.add_vertex("Y");
            other.add_edge("X", "Y");

            Assert::ExpectException<InvalidIteratorException>([&graph]() {
                graph.erase_edge(graph.edges_end());
            });
            Assert::ExpectException<InvalidIteratorException>([&graph, &other]() {
                graph.erase_edge(other.edges_begin());
            });
        }

        TEST_METHOD(ErasesAllVerticesWithIterators)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            while (graph.begin() != graph.end()) {
                graph.erase_vertex(graph.begin());
            }
            Assert::IsTrue(graph.empty());
            Assert::IsTrue(graph.edge_count() == 0);
        }

        TEST_METHOD(ErasesAllEdgesWithIterators)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            while (graph.edges_begin() != graph.edges_end()) {
                graph.erase_edge(graph.edges_begin());
            }
            Assert::IsTrue(graph.edge_count() == 0);
            Assert::IsTrue(graph.vertex_count() == 4);
        }

        TEST_METHOD(RemovesVertexWithSelfLoop)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_edge("A", "A");
            graph.add_edge("A", "B");

            graph.remove_vertex("A");
            Assert::IsTrue(graph.vertex_count() == 1);
            Assert::IsTrue(graph.edge_count() == 0);
            Assert::IsFalse(graph.has_edge("A", "A"));
            Assert::IsFalse(graph.has_edge("A", "B"));
        }
    };

    TEST_CLASS(IteratorTests)
    {
    public:
        TEST_METHOD(VertexIteratorsForwardAndReverse)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();

            const auto forward = CollectStrings(graph.begin(), graph.end());
            Assert::IsTrue(forward ==
                (std::vector<std::string>{ "A", "B", "C", "D" }));

            const auto reverse = CollectStrings(graph.rbegin(), graph.rend());
            Assert::IsTrue(reverse ==
                (std::vector<std::string>{ "D", "C", "B", "A" }));
        }

        TEST_METHOD(ConstVertexIterators)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();

            const auto forward = CollectStrings(graph.begin(), graph.end());
            const auto cforward = CollectStrings(graph.cbegin(), graph.cend());
            const auto creverse = CollectStrings(graph.crbegin(), graph.crend());

            Assert::IsTrue(forward == cforward);
            Assert::IsTrue(creverse ==
                (std::vector<std::string>{ "D", "C", "B", "A" }));
        }

        TEST_METHOD(IteratorIncrementDecrementAndComparison)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");

            auto it = graph.begin();
            Assert::AreEqual(std::string("A"), *it);
            auto old = it++;
            Assert::AreEqual(std::string("A"), *old);
            Assert::AreEqual(std::string("B"), *it);
            auto oldAgain = it--;
            Assert::AreEqual(std::string("B"), *oldAgain);
            Assert::AreEqual(std::string("A"), *it);
            ++it;
            Assert::AreEqual(std::string("B"), *it);
            --it;
            Assert::AreEqual(std::string("A"), *it);
            Assert::IsTrue(it != graph.end());
        }

        TEST_METHOD(EmptyVertexIterators)
        {
            DirectedGraph<int> graph;
            Assert::IsTrue(graph.begin() == graph.end());
            Assert::IsTrue(graph.rbegin() == graph.rend());
            Assert::IsTrue(graph.cbegin() == graph.cend());
            Assert::IsTrue(graph.crbegin() == graph.crend());
            Assert::IsTrue(CollectStrings(graph.cbegin(), graph.cend()).empty());
        }

        TEST_METHOD(EdgeIteratorsForwardAndReverse)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();

            const auto forward = CollectStrings(graph.edges_begin(), graph.edges_end());
            Assert::IsTrue(forward == (std::vector<std::string>{
                "A->B", "A->C", "B->D", "C->D", "D->A" }));

            const auto reverse = CollectStrings(graph.edges_rbegin(), graph.edges_rend());
            Assert::IsTrue(reverse == (std::vector<std::string>{
                "D->A", "C->D", "B->D", "A->C", "A->B" }));
        }

        TEST_METHOD(ConstEdgeIterators)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();

            const auto forward = CollectStrings(graph.edges_cbegin(), graph.edges_cend());
            const auto reverse = CollectStrings(graph.edges_crbegin(), graph.edges_crend());

            Assert::IsTrue(forward == (std::vector<std::string>{
                "A->B", "A->C", "B->D", "C->D", "D->A" }));
            Assert::IsTrue(reverse.size() == 5);
            Assert::AreEqual(std::string("D->A"), reverse[0]);
        }

        TEST_METHOD(EdgeIteratorIncrementDecrement)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_edge("A", "B");

            auto it = graph.edges_begin();
            Assert::AreEqual(std::string("A->B"), ToString(*it));
            auto next = it++;
            Assert::AreEqual(std::string("A->B"), ToString(*next));
            Assert::IsTrue(it == graph.edges_end());
            --it;
            Assert::AreEqual(std::string("A->B"), ToString(*it));
        }

        TEST_METHOD(IncidentEdgeIteratorsForwardReverseAndConst)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();

            const auto forward = CollectStrings(
                graph.incident_edges_begin("A"), graph.incident_edges_end("A"));
            Assert::IsTrue(forward ==
                (std::vector<std::string>{ "A->B", "A->C", "D->A" }));

            const auto reverse = CollectStrings(
                graph.incident_edges_rbegin("A"), graph.incident_edges_rend("A"));
            Assert::IsTrue(reverse ==
                (std::vector<std::string>{ "D->A", "A->C", "A->B" }));

            const auto cforward = CollectStrings(
                graph.incident_edges_cbegin("A"), graph.incident_edges_cend("A"));
            const auto creverse = CollectStrings(
                graph.incident_edges_crbegin("A"), graph.incident_edges_crend("A"));
            Assert::IsTrue(cforward == forward);
            Assert::IsTrue(creverse == reverse);
        }

        TEST_METHOD(IncidentEdgesForIsolatedVertexAreEmpty)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            graph.add_vertex("Isolated");

            Assert::IsTrue(graph.incident_edges_cbegin("Isolated") ==
                graph.incident_edges_cend("Isolated"));
            Assert::IsTrue(CollectStrings(graph.incident_edges_cbegin("Isolated"),
                graph.incident_edges_cend("Isolated")).empty());
        }

        TEST_METHOD(AdjacentVertexIteratorsForwardReverseAndConst)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();

            const auto forward = CollectStrings(
                graph.adjacent_vertices_begin("A"), graph.adjacent_vertices_end("A"));
            Assert::IsTrue(forward == (std::vector<std::string>{ "B", "C" }));

            const auto reverse = CollectStrings(
                graph.adjacent_vertices_rbegin("A"), graph.adjacent_vertices_rend("A"));
            Assert::IsTrue(reverse == (std::vector<std::string>{ "C", "B" }));

            const auto cforward = CollectStrings(
                graph.adjacent_vertices_cbegin("A"), graph.adjacent_vertices_cend("A"));
            const auto creverse = CollectStrings(
                graph.adjacent_vertices_crbegin("A"), graph.adjacent_vertices_crend("A"));
            Assert::IsTrue(cforward == forward);
            Assert::IsTrue(creverse == reverse);
        }

        TEST_METHOD(AdjacentVerticesForSinkAreEmpty)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            graph.add_vertex("Sink");

            Assert::IsTrue(graph.adjacent_vertices_cbegin("Sink") ==
                graph.adjacent_vertices_cend("Sink"));
            Assert::IsTrue(CollectStrings(graph.adjacent_vertices_cbegin("Sink"),
                graph.adjacent_vertices_cend("Sink")).empty());
        }
    };

    TEST_CLASS(CopyComparisonTests)
    {
    public:
        TEST_METHOD(CopyConstructorPerformsDeepCopy)
        {
            DirectedGraph<std::string> original = MakeSampleGraph();
            DirectedGraph<std::string> copy(original);

            Assert::IsTrue(original == copy);
            copy.add_vertex("Z");
            copy.add_edge("Z", "A");

            Assert::IsFalse(original.has_vertex("Z"));
            Assert::IsFalse(original.has_edge("Z", "A"));
            Assert::IsFalse(original == copy);
        }

        TEST_METHOD(AssignmentOperatorReplacesState)
        {
            DirectedGraph<std::string> original = MakeSampleGraph();
            DirectedGraph<std::string> assigned;
            assigned.add_vertex("Old");
            assigned.add_edge("Old", "Old");

            assigned = original;
            Assert::IsTrue(assigned == original);
            Assert::IsFalse(assigned.has_vertex("Old"));
        }

        TEST_METHOD(SelfAssignmentKeepsGraphIntact)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            graph = graph;
            Assert::IsTrue(graph.vertex_count() == 4);
            Assert::IsTrue(graph.edge_count() == 5);
            Assert::IsTrue(graph.has_edge("A", "B"));
        }

        TEST_METHOD(EqualityIgnoresInsertionOrder)
        {
            DirectedGraph<std::string> first;
            first.add_vertex("A");
            first.add_vertex("B");
            first.add_edge("A", "B");

            DirectedGraph<std::string> second;
            second.add_vertex("B");
            second.add_vertex("A");
            second.add_edge("A", "B");

            Assert::IsTrue(first == second);
            Assert::IsFalse(first != second);
        }

        TEST_METHOD(InequalityDetectsDifferentVerticesAndEdges)
        {
            DirectedGraph<std::string> first = MakeSampleGraph();
            DirectedGraph<std::string> differentVertices( first);
            differentVertices.add_vertex("Z");
            Assert::IsTrue(first != differentVertices);

            DirectedGraph<std::string> differentEdges(first);
            differentEdges.remove_edge("A", "B");
            Assert::IsTrue(first != differentEdges);
        }

        TEST_METHOD(OrderingOperators)
        {
            DirectedGraph<std::string> first;
            first.add_vertex("A");
            first.add_vertex("B");
            first.add_edge("A", "B");

            DirectedGraph<std::string> second(first);
            second.add_vertex("C");

            Assert::IsTrue(first < second);
            Assert::IsFalse(second < first);
            Assert::IsTrue(second > first);
            Assert::IsTrue(first <= second);
            Assert::IsTrue(second >= first);
            Assert::IsTrue(first <= first);
            Assert::IsTrue(first >= first);
            Assert::IsFalse(first > first);
            Assert::IsFalse(first < first);
        }

        TEST_METHOD(OrdersByEdgesWhenVerticesAreEqual)
        {
            DirectedGraph<std::string> first;
            first.add_vertex("A");
            first.add_vertex("B");
            first.add_vertex("C");
            first.add_edge("A", "B");

            DirectedGraph<std::string> second(first);
            second.remove_edge("A", "B");
            second.add_edge("A", "C");

            Assert::IsTrue(first < second);
            Assert::IsTrue(second > first);
        }

        TEST_METHOD(ClearOnCopyDoesNotAffectOriginal)
        {
            DirectedGraph<std::string> original = MakeSampleGraph();
            DirectedGraph<std::string> copy(original);
            copy.clear();

            Assert::IsTrue(copy.empty());
            Assert::IsFalse(original.empty());
            Assert::IsTrue(original.vertex_count() == 4);
        }

        TEST_METHOD(StreamOutputUsesIterators)
        {
            DirectedGraph<std::string> graph;
            graph.add_vertex("A");
            graph.add_vertex("B");
            graph.add_edge("A", "B");

            std::ostringstream stream;
            stream << graph;
            Assert::AreEqual(
                std::string("Graph{vertices=[A, B], edges=[A->B]}"),
                stream.str());
        }

        TEST_METHOD(StreamOutputForEmptyGraph)
        {
            DirectedGraph<int> graph;
            std::ostringstream stream;
            stream << graph;
            Assert::AreEqual(
                std::string("Graph{vertices=[], edges=[]}"),
                stream.str());
        }
    };

    TEST_CLASS(AccessTests)
    {
    public:
        TEST_METHOD(FindVertexReturnsIteratorOrEnd)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            auto found = graph.find_vertex("C");
            Assert::IsTrue(found != graph.end());
            Assert::AreEqual(std::string("C"), *found);
            Assert::IsTrue(graph.find_vertex("Z") == graph.end());

            const DirectedGraph<std::string>& constGraph = graph;
            auto constFound = constGraph.find_vertex("D");
            Assert::IsTrue(constFound != constGraph.end());
            Assert::AreEqual(std::string("D"), *constFound);
            Assert::IsTrue(constGraph.find_vertex("Z") == constGraph.end());
        }

        TEST_METHOD(FindEdgeReturnsIteratorOrEnd)
        {
            DirectedGraph<std::string> graph = MakeSampleGraph();
            auto found = graph.find_edge("A", "B");
            Assert::IsTrue(found != graph.edges_end());
            Assert::AreEqual(std::string("A->B"), ToString(*found));
            Assert::IsTrue(graph.find_edge("B", "A") == graph.edges_end());
            Assert::IsTrue(graph.find_edge("Z", "A") == graph.edges_end());

            const DirectedGraph<std::string>& constGraph = graph;
            auto constFound = constGraph.find_edge("C", "D");
            Assert::IsTrue(constFound != constGraph.edges_end());
            Assert::AreEqual(std::string("C->D"), ToString(*constFound));
            Assert::IsTrue(constGraph.find_edge("B", "A") == constGraph.edges_end());
        }

        TEST_METHOD(AccessesVertexValue)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();
            Assert::AreEqual(std::string("A"), graph.vertex_value("A"));
            Assert::ExpectException<VertexNotFoundException>([&graph]() {
                graph.vertex_value("Z");
            });
        }

        TEST_METHOD(AccessesEdgeValues)
        {
            const DirectedGraph<std::string> graph = MakeSampleGraph();
            const auto edge = graph.edge_values("A", "B");
            Assert::AreEqual(std::string("A"), edge.from);
            Assert::AreEqual(std::string("B"), edge.to);
            Assert::IsTrue(edge == DirectedGraph<std::string>::Edge("A", "B"));

            Assert::ExpectException<EdgeNotFoundException>([&graph]() {
                graph.edge_values("B", "A");
            });
            Assert::ExpectException<VertexNotFoundException>([&graph]() {
                graph.edge_values("Z", "A");
            });
        }
    };

    TEST_CLASS(CustomTypeTests)
    {
    public:
        TEST_METHOD(StoresUserDefinedCityValues)
        {
            const City minsk("Minsk", 2000000);
            const City brest("Brest", 350000);
            const City gomel("Gomel", 500000);

            DirectedGraph<City> graph;
            graph.add_vertex(minsk);
            graph.add_vertex(brest);
            graph.add_vertex(gomel);
            graph.add_edge(minsk, brest);
            graph.add_edge(brest, gomel);

            Assert::IsTrue(graph.vertex_count() == 3);
            Assert::IsTrue(graph.edge_count() == 2);
            Assert::IsTrue(graph.has_vertex(City("Minsk", 1)));
            Assert::IsTrue(graph.has_edge(minsk, brest));
            Assert::IsTrue(graph.out_degree(minsk) == 1);
            Assert::IsTrue(graph.in_degree(gomel) == 1);

            std::ostringstream stream;
            stream << graph;
            const std::string text = stream.str();
            Assert::IsTrue(text.find("Minsk(2000000)->Brest(350000)") !=
                std::string::npos);
        }
    };

    TEST_CLASS(ExceptionTests)
    {
    public:
        TEST_METHOD(DefaultMessages)
        {
            VertexNotFoundException vertexError;
            EdgeNotFoundException edgeError;
            DuplicateVertexException duplicateVertexError;
            DuplicateEdgeException duplicateEdgeError;
            InvalidIteratorException iteratorError;

            Assert::AreEqual(std::string("Vertex not found"),
                std::string(vertexError.what()));
            Assert::AreEqual(std::string("Edge not found"),
                std::string(edgeError.what()));
            Assert::AreEqual(std::string("Vertex already exists"),
                std::string(duplicateVertexError.what()));
            Assert::AreEqual(std::string("Edge already exists"),
                std::string(duplicateEdgeError.what()));
            Assert::AreEqual(std::string("Iterator does not belong to this graph"),
                std::string(iteratorError.what()));
        }

        TEST_METHOD(CustomMessages)
        {
            VertexNotFoundException vertexError("custom vertex");
            Assert::AreEqual(std::string("custom vertex"),
                std::string(vertexError.what()));
            GraphException custom("custom graph");
            Assert::AreEqual(std::string("custom graph"), std::string(custom.what()));
        }

        TEST_METHOD(InheritanceHierarchy)
        {
            VertexNotFoundException vertexError;
            EdgeNotFoundException edgeError;
            DuplicateVertexException duplicateVertexError;
            DuplicateEdgeException duplicateEdgeError;
            InvalidIteratorException iteratorError;

            Assert::IsTrue(dynamic_cast<const GraphException*>(&vertexError) != nullptr);
            Assert::IsTrue(dynamic_cast<const GraphException*>(&edgeError) != nullptr);
            Assert::IsTrue(dynamic_cast<const GraphException*>(&duplicateVertexError) != nullptr);
            Assert::IsTrue(dynamic_cast<const GraphException*>(&duplicateEdgeError) != nullptr);
            Assert::IsTrue(dynamic_cast<const GraphException*>(&iteratorError) != nullptr);
            Assert::IsTrue(dynamic_cast<const std::exception*>(&vertexError) != nullptr);

            bool caughtAsBase = false;
            try {
                throw EdgeNotFoundException();
            }
            catch (const GraphException&) {
                caughtAsBase = true;
            }
            Assert::IsTrue(caughtAsBase);
        }
    };
}
