#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "Windows.h"

#include <iostream>
#include <limits>
#include <string>

#include "City.h"
#include "DirectedGraph.h"
#include "GraphExceptions.h"

namespace {

    template <typename Iterator>
    void printRange(const std::string& title, Iterator begin, Iterator end) {
        std::cout << title << ": ";
        if (begin == end) {
            std::cout << "(пусто)\n";
            return;
        }

        bool first = true;
        for (Iterator it = begin; it != end; ++it) {
            if (!first) {
                std::cout << " | ";
            }
            first = false;
            std::cout << *it;
        }
        std::cout << '\n';
    }

    std::string readLine(const std::string& prompt) {
        std::cout << prompt;
        std::string value;
        std::getline(std::cin >> std::ws, value);
        return value;
    }

    void initializeDemo(DirectedGraph<std::string>& graph) {
        for (const char* name : { "A", "B", "C", "D", "E" }) {
            graph.add_vertex(name);
        }
        graph.add_edge("A", "B");
        graph.add_edge("A", "C");
        graph.add_edge("B", "D");
        graph.add_edge("C", "D");
        graph.add_edge("D", "E");
        graph.add_edge("E", "A");
    }

    void printMenu() {
        std::cout << "\n=== Графы: вариант 6 (ориентированный граф, список смежности) ===\n"
            << " 1. Показать граф и количество элементов\n"
            << " 2. Добавить вершину\n"
            << " 3. Добавить ребро\n"
            << " 4. Удалить вершину по значению\n"
            << " 5. Удалить ребро по значениям\n"
            << " 6. Удалить первую вершину через итератор\n"
            << " 7. Удалить первое ребро через итератор\n"
            << " 8. Проверить наличие вершины и ребра\n"
            << " 9. Количество вершин/рёбер и степени\n"
            << "10. Итераторы вершин (прямой, обратный, константный)\n"
            << "11. Итераторы рёбер (прямой, обратный, константный)\n"
            << "12. Инцидентные рёбра вершины\n"
            << "13. Смежные вершины\n"
            << "14. Копирование, присваивание и сравнение графов\n"
            << "15. Очистить граф\n"
            << "16. Демонстрация исключений\n"
            << "17. Демонстрация пользовательского типа City\n"
            << " 0. Выход\n"
            << "Выбор: ";
    }

    void demonstrateVertexIterators(DirectedGraph<std::string>& graph) {
        printRange("Вершины (begin/end)", graph.begin(), graph.end());
        printRange("Вершины (rbegin/rend)", graph.rbegin(), graph.rend());
        printRange("Вершины (cbegin/cend)", graph.cbegin(), graph.cend());
        printRange("Вершины (crbegin/crend)", graph.crbegin(), graph.crend());
    }

    void demonstrateEdgeIterators(DirectedGraph<std::string>& graph) {
        printRange("Рёбра (edges_begin/edges_end)",
            graph.edges_begin(), graph.edges_end());
        printRange("Рёбра (edges_rbegin/edges_rend)",
            graph.edges_rbegin(), graph.edges_rend());
        printRange("Рёбра (edges_cbegin/edges_cend)",
            graph.edges_cbegin(), graph.edges_cend());
        printRange("Рёбра (edges_crbegin/edges_crend)",
            graph.edges_crbegin(), graph.edges_crend());
    }

    void demonstrateIncidentEdges(DirectedGraph<std::string>& graph) {
        const std::string vertex = readLine("Вершина: ");
        printRange("Инцидентные рёбра (начало/конец)",
            graph.incident_edges_begin(vertex), graph.incident_edges_end(vertex));
        printRange("Инцидентные рёбра (обратно)",
            graph.incident_edges_rbegin(vertex), graph.incident_edges_rend(vertex));
        printRange("Инцидентные рёбра (константно)",
            graph.incident_edges_cbegin(vertex), graph.incident_edges_cend(vertex));
        printRange("Инцидентные рёбра (константно, обратно)",
            graph.incident_edges_crbegin(vertex), graph.incident_edges_crend(vertex));
    }

    void demonstrateAdjacentVertices(DirectedGraph<std::string>& graph) {
        const std::string vertex = readLine("Вершина: ");
        printRange("Смежные вершины (начало/конец)",
            graph.adjacent_vertices_begin(vertex), graph.adjacent_vertices_end(vertex));
        printRange("Смежные вершины (обратно)",
            graph.adjacent_vertices_rbegin(vertex), graph.adjacent_vertices_rend(vertex));
        printRange("Смежные вершины (константно)",
            graph.adjacent_vertices_cbegin(vertex), graph.adjacent_vertices_cend(vertex));
        printRange("Смежные вершины (константно, обратно)",
            graph.adjacent_vertices_crbegin(vertex), graph.adjacent_vertices_crend(vertex));
    }

    void demonstrateComparisons(DirectedGraph<std::string>& graph) {
        DirectedGraph<std::string> copy(graph);
        std::cout << "Копия конструктором копирования: " << copy << '\n';
        std::cout << "graph == copy: " << (graph == copy ? "да" : "нет") << '\n';

        DirectedGraph<std::string> assigned;
        assigned = graph;
        std::cout << "Присваивание копированием даёт равный граф: "
            << (graph == assigned ? "да" : "нет") << '\n';

        copy.add_vertex("Z");
        std::cout << "После добавления Z копия отличается: "
            << (graph != copy ? "да" : "нет") << '\n';
        std::cout << "Сравнения порядка: graph<copy=" << (graph < copy ? "да" : "нет")
            << ", graph>copy=" << (graph > copy ? "да" : "нет")
            << ", graph<=copy=" << (graph <= copy ? "да" : "нет")
            << ", graph>=copy=" << (graph >= copy ? "да" : "нет") << '\n';

        copy.clear();
        std::cout << "После clear копия пуста: " << (copy.empty() ? "да" : "нет") << '\n';
        std::cout << "Исходный граф не изменился: " << graph << '\n';

        assigned = assigned;
        std::cout << "Самоприсваивание корректно: " << (assigned == graph ? "да" : "нет")
            << '\n';
    }

    void demonstrateExceptions() {
        DirectedGraph<std::string> sample;
        sample.add_vertex("A");
        sample.add_vertex("B");
        sample.add_edge("A", "B");

        try {
            sample.add_vertex("A");
        }
        catch (const GraphException& ex) {
            std::cout << "1) " << ex.what() << '\n';
        }

        try {
            sample.add_edge("A", "B");
        }
        catch (const GraphException& ex) {
            std::cout << "2) " << ex.what() << '\n';
        }

        try {
            sample.add_edge("A", "C");
        }
        catch (const GraphException& ex) {
            std::cout << "3) " << ex.what() << '\n';
        }

        try {
            sample.remove_vertex("C");
        }
        catch (const GraphException& ex) {
            std::cout << "4) " << ex.what() << '\n';
        }

        try {
            sample.remove_edge("B", "A");
        }
        catch (const GraphException& ex) {
            std::cout << "5) " << ex.what() << '\n';
        }

        try {
            DirectedGraph<std::string> other;
            other.add_vertex("X");
            sample.erase_vertex(other.begin());
        }
        catch (const GraphException& ex) {
            std::cout << "6) " << ex.what() << '\n';
        }

        try {
            sample.erase_edge(sample.edges_end());
        }
        catch (const GraphException& ex) {
            std::cout << "7) " << ex.what() << '\n';
        }
    }

    void demonstrateCustomType() {
        const City minsk("Minsk", 2000000);
        const City brest("Brest", 350000);
        const City gomel("Gomel", 500000);
        const City vitebsk("Vitebsk", 370000);

        DirectedGraph<City> cities;
        cities.add_vertex(minsk);
        cities.add_vertex(brest);
        cities.add_vertex(gomel);
        cities.add_vertex(vitebsk);
        cities.add_edge(minsk, brest);
        cities.add_edge(minsk, gomel);
        cities.add_edge(brest, gomel);
        cities.add_edge(gomel, vitebsk);
        cities.add_edge(vitebsk, minsk);

        std::cout << "Граф городов: " << cities << '\n';
        printRange("Вершины-города", cities.cbegin(), cities.cend());
        printRange("Рёбра-города", cities.edges_cbegin(), cities.edges_cend());
        printRange("Смежные с Minsk",
            cities.adjacent_vertices_cbegin(minsk), cities.adjacent_vertices_cend(minsk));
        printRange("Инцидентные Minsk",
            cities.incident_edges_cbegin(minsk), cities.incident_edges_cend(minsk));
        std::cout << "Степень Minsk: " << cities.degree(minsk)
            << " (исходящая " << cities.out_degree(minsk)
            << ", входящая " << cities.in_degree(minsk) << ")\n";
    }

} // namespace

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    DirectedGraph<std::string> graph;
    initializeDemo(graph);

    bool running = true;
    while (running) {
        printMenu();
        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cout << "Введите число.\n";
            continue;
        }

        try {
            switch (choice) {
            case 1: {
                std::cout << "Граф: " << graph << '\n';
                std::cout << "Вершин: " << graph.vertex_count()
                    << ", рёбер: " << graph.edge_count()
                    << ", пуст: " << (graph.empty() ? "да" : "нет") << '\n';
                break;
            }
            case 2: {
                const std::string name = readLine("Имя новой вершины: ");
                graph.add_vertex(name);
                std::cout << "Вершина добавлена.\n";
                break;
            }
            case 3: {
                const std::string from = readLine("Начальная вершина: ");
                const std::string to = readLine("Конечная вершина: ");
                graph.add_edge(from, to);
                std::cout << "Ребро добавлено.\n";
                break;
            }
            case 4: {
                const std::string name = readLine("Имя удаляемой вершины: ");
                graph.remove_vertex(name);
                std::cout << "Вершина и все инцидентные рёбра удалены.\n";
                break;
            }
            case 5: {
                const std::string from = readLine("Начальная вершина: ");
                const std::string to = readLine("Конечная вершина: ");
                graph.remove_edge(from, to);
                std::cout << "Ребро удалено.\n";
                break;
            }
            case 6: {
                if (graph.begin() == graph.end()) {
                    std::cout << "Граф не содержит вершин.\n";
                    break;
                }
                std::cout << "Удаляется вершина: " << *graph.begin() << '\n';
                graph.erase_vertex(graph.begin());
                std::cout << "Готово.\n";
                break;
            }
            case 7: {
                if (graph.edges_begin() == graph.edges_end()) {
                    std::cout << "Граф не содержит рёбер.\n";
                    break;
                }
                std::cout << "Удаляется ребро: " << *graph.edges_begin() << '\n';
                graph.erase_edge(graph.edges_begin());
                std::cout << "Готово.\n";
                break;
            }
            case 8: {
                const std::string vertex = readLine("Вершина: ");
                std::cout << "Вершина присутствует: "
                    << (graph.has_vertex(vertex) ? "да" : "нет") << '\n';
                const std::string from = readLine("Ребро, начальная вершина: ");
                const std::string to = readLine("Ребро, конечная вершина: ");
                std::cout << "Ребро присутствует: "
                    << (graph.has_edge(from, to) ? "да" : "нет") << '\n';
                break;
            }
            case 9: {
                const std::string vertex = readLine("Вершина для степеней: ");
                std::cout << "Степень (in+out): " << graph.degree(vertex)
                    << ", исходящая: " << graph.out_degree(vertex)
                    << ", входящая: " << graph.in_degree(vertex) << '\n';
                const std::string from = readLine("Ребро, начальная вершина: ");
                const std::string to = readLine("Ребро, конечная вершина: ");
                const auto edge = graph.edge_values(from, to);
                std::cout << "Степень ребра " << edge << ": "
                    << graph.edge_degree(edge) << '\n';
                break;
            }
            case 10:
                demonstrateVertexIterators(graph);
                break;
            case 11:
                demonstrateEdgeIterators(graph);
                break;
            case 12:
                demonstrateIncidentEdges(graph);
                break;
            case 13:
                demonstrateAdjacentVertices(graph);
                break;
            case 14:
                demonstrateComparisons(graph);
                break;
            case 15:
                graph.clear();
                std::cout << "Граф очищен. Пуст: " << (graph.empty() ? "да" : "нет") << '\n';
                break;
            case 16:
                demonstrateExceptions();
                break;
            case 17:
                demonstrateCustomType();
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Неизвестная команда.\n";
                break;
            }
        }
        catch (const GraphException& ex) {
            std::cerr << "Ошибка графа: " << ex.what() << '\n';
        }
        catch (const std::exception& ex) {
            std::cerr << "Ошибка: " << ex.what() << '\n';
        }
    }

    std::cout << "Работа завершена.\n";
    return 0;
}
