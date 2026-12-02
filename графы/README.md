# Лабораторная работа №4. Задание 2. Вариант 6

## Вариант

**2.1.6. Ориентированный граф (список смежности).**

Реализован обобщённый (шаблонный) контейнер `DirectedGraph<T>` для
ориентированного графа. Внутреннее представление — список смежности:
для каждой вершины хранятся исходящие, входящие и инцидентные рёбра.
Способ хранения не раскрывается наружу — доступ к элементам выполняется
только через методы и итераторы.

> Задание 1 этой же лабораторной работы (вариант 6: сортировка вставками и
> сортировка подсчётом) реализовано в соседнем решении `../сортировка`.

## Состав проекта

| Файл | Назначение |
|---|---|
| `графы/DirectedGraph.h` | Шаблонный контейнер `DirectedGraph<T>` |
| `графы/GraphExceptions.h` | Иерархия исключений графа |
| `графы/City.h` | Пользовательский тип значения вершины для демонстрации |
| `графы/графы.cpp` | Консольное меню и демонстрация всех возможностей |
| `UnitTest1/UnitTest1.cpp` | 52 модульных теста Visual Studio (CppUnitTest) |
| `графы.slnx` | Решение (x64 и x86, Debug и Release) |
| `README.md` | Документация проекта |

## Соответствие требованиям задания

| Требование | Реализация |
|---|---|
| Параметр обобщённого типа для значения вершины | `DirectedGraph<T>` |
| Публичные псевдонимы типов | `value_type`, `size_type`, `difference_type`, `Edge`, типы всех итераторов и обратных итераторов |
| Конструктор по умолчанию | `DirectedGraph()` |
| Конструктор копирования | `DirectedGraph(const DirectedGraph&)` — глубокое копирование |
| Деструктор | `~DirectedGraph()` |
| Проверка на пустоту | `empty()` |
| Очистка | `clear()` |
| Присваивание копированием | `operator=` через копирование и обмен |
| Сравнения | `==`, `!=`, `<`, `>`, `<=`, `>=` |
| Доступ к элементам | `vertex_value`, `edge_values`, `find_vertex`, `find_edge`, итераторы |
| Добавление вершин и рёбер | `add_vertex`, `add_edge` |
| Удаление вершин и рёбер | `remove_vertex`, `remove_edge`, `erase_vertex`, `erase_edge` |
| Двунаправленный итератор вершин | `VertexIterator` / `ConstVertexIterator` |
| Двунаправленный итератор рёбер | `EdgeIterator` / `ConstEdgeIterator`, значение — `Edge` (пара вершин) |
| Двунаправленный итератор инцидентных рёбер | `IncidentEdgeIterator` / `ConstIncidentEdgeIterator` |
| Двунаправленный итератор смежных вершин | `AdjacentVertexIterator` / `ConstAdjacentVertexIterator` |
| Удаление вершины по итератору | `erase_vertex(VertexIterator)` возвращает итератор на следующую вершину |
| Удаление ребра по итератору | `erase_edge(EdgeIterator)` возвращает итератор на следующее ребро |
| Обратные итераторы для всех видов | `rbegin/rend`, `crbegin/crend`, `edges_rbegin/rend`, `incident_edges_rbegin/rend`, `adjacent_vertices_rbegin/rend` и константные варианты |
| Константные итераторы для всех видов | `cbegin/cend`, `edges_cbegin/cend`, `incident_edges_cbegin/cend`, `adjacent_vertices_cbegin/cend` |
| Текстовое представление через итераторы | `operator<<` с `std::for_each` по итераторам вершин и рёбер |
| Исключения при ошибках | `GraphException` и наследники |
| Меню | `графы.cpp` |
| Unit-тесты | проект `UnitTest1`, 52 теста |

## Проверка присутствия и степени

- `has_vertex(value)` — есть ли вершина;
- `has_edge(from, to)` — есть ли ориентированное ребро `from -> to`;
- `vertex_count()`, `edge_count()`, `size()`;
- `out_degree(value)` — число исходящих рёбер;
- `in_degree(value)` — число входящих рёбер;
- `degree(value)` — суммарная степень (`in + out`);
- `degree_of_edge(edge)` / `edge_degree(edge)` — степень ребра как
  `out_degree(edge.from) + in_degree(edge.to)`.

Для петли `A -> A` получается `out_degree = 1`, `in_degree = 1`,
`degree = 2`; в переборе инцидентных рёбер петля встречается один раз.

## API контейнера

```cpp
template <typename T>
class DirectedGraph {
public:
    using value_type = T;
    using size_type = std::size_t;

    struct Edge { T from; T to; };

    using VertexIterator = /* ... */;
    using ConstVertexIterator = /* ... */;
    using EdgeIterator = /* ... */;
    using ConstEdgeIterator = /* ... */;
    using IncidentEdgeIterator = /* ... */;
    using ConstIncidentEdgeIterator = /* ... */;
    using AdjacentVertexIterator = /* ... */;
    using ConstAdjacentVertexIterator = /* ... */;

    DirectedGraph();
    DirectedGraph(const DirectedGraph& other);
    DirectedGraph& operator=(const DirectedGraph& other);
    ~DirectedGraph();

    bool empty() const;
    size_type size() const;
    size_type vertex_count() const;
    size_type edge_count() const;

    bool has_vertex(const T& value) const;
    bool has_edge(const T& from, const T& to) const;

    size_type out_degree(const T& value) const;
    size_type in_degree(const T& value) const;
    size_type degree(const T& value) const;
    size_type degree_of_edge(const Edge& edge) const;

    void add_vertex(const T& value);
    void add_vertex(T&& value);
    void add_edge(const T& from, const T& to);

    void remove_vertex(const T& value);
    void remove_edge(const T& from, const T& to);
    VertexIterator erase_vertex(VertexIterator position);
    EdgeIterator erase_edge(EdgeIterator position);

    void clear();

    VertexIterator find_vertex(const T& value);
    ConstVertexIterator find_vertex(const T& value) const;
    EdgeIterator find_edge(const T& from, const T& to);
    ConstEdgeIterator find_edge(const T& from, const T& to) const;

    const T& vertex_value(const T& value) const;
    Edge edge_values(const T& from, const T& to) const;

    // Перебор вершин.
    VertexIterator begin();
    VertexIterator end();
    ConstVertexIterator cbegin() const;
    ConstVertexIterator cend() const;
    reverse_iterator rbegin();
    reverse_iterator rend();
    const_reverse_iterator crbegin() const;
    const_reverse_iterator crend() const;

    // Перебор всех рёбер.
    EdgeIterator edges_begin();
    EdgeIterator edges_end();
    ConstEdgeIterator edges_cbegin() const;
    ConstEdgeIterator edges_cend() const;
    edge_reverse_iterator edges_rbegin();
    edge_reverse_iterator edges_rend();
    const_edge_reverse_iterator edges_crbegin() const;
    const_edge_reverse_iterator edges_crend() const;

    // Перебор рёбер, инцидентных вершине.
    IncidentEdgeIterator incident_edges_begin(const T& value);
    IncidentEdgeIterator incident_edges_end(const T& value);
    ConstIncidentEdgeIterator incident_edges_cbegin(const T& value) const;
    ConstIncidentEdgeIterator incident_edges_cend(const T& value) const;
    incident_edge_reverse_iterator incident_edges_rbegin(const T& value);
    incident_edge_reverse_iterator incident_edges_rend(const T& value);
    const_incident_edge_reverse_iterator incident_edges_crbegin(const T& value) const;
    const_incident_edge_reverse_iterator incident_edges_crend(const T& value) const;

    // Перебор вершин, смежных данной (по исходящим рёбрам).
    AdjacentVertexIterator adjacent_vertices_begin(const T& value);
    AdjacentVertexIterator adjacent_vertices_end(const T& value);
    ConstAdjacentVertexIterator adjacent_vertices_cbegin(const T& value) const;
    ConstAdjacentVertexIterator adjacent_vertices_cend(const T& value) const;
    adjacent_vertex_reverse_iterator adjacent_vertices_rbegin(const T& value);
    adjacent_vertex_reverse_iterator adjacent_vertices_rend(const T& value);
    const_adjacent_vertex_reverse_iterator adjacent_vertices_crbegin(const T& value) const;
    const_adjacent_vertex_reverse_iterator adjacent_vertices_crend(const T& value) const;

    bool operator==(const DirectedGraph& other) const;
    bool operator!=(const DirectedGraph& other) const;
    bool operator<(const DirectedGraph& other) const;
    bool operator>(const DirectedGraph& other) const;
    bool operator<=(const DirectedGraph& other) const;
    bool operator>=(const DirectedGraph& other) const;
};

template <typename T>
std::ostream& operator<<(std::ostream& out, const DirectedGraph<T>& graph);
```

## Исключения

| Исключение | Причина | Сообщение по умолчанию |
|---|---|---|
| `GraphException` | Базовое исключение | — |
| `VertexNotFoundException` | Вершина не найдена | `Vertex not found` |
| `EdgeNotFoundException` | Ребро не найдено | `Edge not found` |
| `DuplicateVertexException` | Вершина уже существует | `Vertex already exists` |
| `DuplicateEdgeException` | Ребро уже существует | `Edge already exists` |
| `InvalidIteratorException` | Итератор не принадлежит графу или указывает на `end()` | `Iterator does not belong to this graph` |

Все исключения наследуются от `GraphException`, которая наследуется от
`std::exception`, поэтому их можно ловить как `const GraphException&` или
как `const std::exception&`.

## Сборка

Откройте `графы.slnx` в Visual Studio 2022/2026, выберите `x64` и `Debug`
или `Release`, затем соберите решение (`Ctrl+Shift+B`). Из Developer Command
Prompt:

```sh
msbuild "графы.slnx" /p:Configuration=Release /p:Platform=x64
```

Собираются:

- `графы` — демонстрационная программа;
- `UnitTest1` — проект модульных тестов Visual Studio.

## Запуск демонстрации

```sh
x64\Release\графы.exe
```

Для корректного отображения русской раскладки программа переключает консоль
в UTF-8 (`SetConsoleOutputCP(CP_UTF8)` и `SetConsoleCP(CP_UTF8)`), а исходники
собираются с ключом `/utf-8`. В Windows Terminal или современной консоли
Windows текст отображается по-русски без дополнительных настроек. В старом
`cmd.exe` при необходимости выполните `chcp 65001` и выберите шрифт с
поддержкой кириллицы.

Меню позволяет:

1. показать граф и количество элементов;
2. добавить вершину;
3. добавить ребро;
4. удалить вершину по значению;
5. удалить ребро по значениям;
6. удалить первую вершину через итератор;
7. удалить первое ребро через итератор;
8. проверить наличие вершины и ребра;
9. вычислить степени вершин и ребра;
10. перебрать вершины прямыми, обратными и константными итераторами;
11. перебрать рёбра прямыми, обратными и константными итераторами;
12. перебрать инцидентные рёбра;
13. перебрать смежные вершины;
14. показать копирование, присваивание и сравнения;
15. очистить граф;
16. посмотреть, как выбрасываются исключения;
17. посмотреть контейнер с пользовательским типом `City`.

## Модульные тесты

Проект `UnitTest1` содержит **52 теста** в шести классах:

| Класс | Что проверяется |
|---|---|
| `BasicContainerTests` | пустой граф, добавление вершин/рёбер, дубликаты, степени, петли, `clear` |
| `ModificationTests` | удаление по значению и по итератору, возврат следующего итератора, невалидные итераторы, каскадное удаление рёбер |
| `IteratorTests` | прямые, обратные и константные итераторы вершин, рёбер, инцидентных рёбер и смежных вершин, пустые диапазоны, `++`/`--` |
| `CopyComparisonTests` | глубокое копирование, присваивание, самоприсваивание, равенство независимо от порядка вставки, все операторы порядка, вывод в поток |
| `AccessTests` | `find_vertex`, `find_edge`, `vertex_value`, `edge_values`, исключения доступа |
| `CustomTypeTests`, `ExceptionTests` | пользовательский тип `City`, сообщения и иерархия исключений |

Сборка и запуск тестов:

```sh
msbuild "UnitTest1\UnitTest1.vcxproj" /p:Configuration=Debug /p:Platform=x64
vstest.console.exe "UnitTest1\x64\Debug\UnitTest1.dll" /Platform:x64
```

Ожидаемый результат: `Всего тестов: 52, Пройдено: 52`.

## Алгоритмическая сложность

| Операция | Сложность |
|---|---|
| Добавление вершины | `O(V)` из-за проверки дубликата |
| Добавление ребра | `O(V + E)` из-за поиска вершин и проверки дубликата |
| Удаление вершины | `O(V + E + deg(v))` |
| Удаление ребра | `O(V + E + deg(v))` |
| Проверка наличия вершины/ребра | `O(V)` / `O(V + E)` |
| Перебор вершин / рёбер | `O(V)` / `O(E)` |
| Перебор инцидентных рёбер / смежных вершин | `O(deg(v))` |

Дополнительная память: `O(V + E)`.

## Особенности реализации

- Значения вершин и рёбер хранятся по значению; итераторы вершин и смежных
  вершин возвращают `const T&`, поэтому изменить ключ в обход внутренних
  проверок нельзя.
- Рёбра представляются значением `Edge { from, to }`, что соответствует
  паре в терминологии задания.
- Списки вершин и рёбер построены на `std::list`, поэтому итераторы
  сохраняют силу при добавлении элементов.
- `operator<` сравнивает графы лексикографически: сначала отсортированные
  вершины, затем отсортированные рёбра. `operator==` не зависит от порядка
  добавления.
- Для вывода используется `std::for_each` по константным итераторам.
