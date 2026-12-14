#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <tuple>
#include <fstream>

using namespace std;

using Vertex = int; // Идентификатор вершины графа (0 .. n - 1)
using Cost   = int; // Вес ребра графа

// Ребро графа, элемент списка рёбер
struct Edge {
  Vertex from; // Начальная вершина ребра
  Vertex to;   // Конечная вершина ребра
  Cost cost;   // Вес ребра

  // Оператор сравнения рёбер (для использования в std::set<Edge> при выводе DOT)
  bool operator<(const Edge& rhs) const {
    return std::tie(from, to, cost) < std::tie(rhs.from, rhs.to, rhs.cost);
  }
};

// Список рёбер
using Edges = vector<Edge>;

// Лес непересекающихся множеств (строго по лекции: Часть 5, слайд 4)
class DisjointSets {
  vector<Vertex> parent_; // Указатели на родительские вершины
  vector<int> rank_;      // Ранги вершин

protected:
  // Объединение множеств с представителями x и y (корнями деревьев)
  void Link(const Vertex& x, const Vertex& y) {
    if (x == y) {
      return;
    }
    if (rank_[x] > rank_[y]) {
      parent_[y] = x;
    } else {
      parent_[x] = y;
      if (rank_[x] == rank_[y]) {
        rank_[y] = rank_[y] + 1;
      }
    }
  }

public:
  // Конструктор леса: создаёт num одноэлементных множеств
  DisjointSets(int num) : parent_(num), rank_(num) {
    for (Vertex v = 0; v < num; ++v) {
      MakeSet(v);
    }
  }

  // Создание одноэлементного множества с представителем x
  void MakeSet(const Vertex& x) {
    parent_[x] = x;
    rank_[x] = 0;
  }

  // Поиск представителя множества, содержащего x (со сжатием путей)
  Vertex FindSet(const Vertex& x) {
    if (x != parent_[x]) {
      parent_[x] = FindSet(parent_[x]);
    }
    return parent_[x];
  }

  // Объединение множеств, содержащих x и y
  void Union(const Vertex& x, const Vertex& y) {
    Link(FindSet(x), FindSet(y));
  }
};

// Алгоритм Краскала построения минимального остовного дерева
// Вход:  num_vertices - количество вершин n, edges - список рёбер графа
// Выход: mst - список рёбер МОД, return - суммарный вес МОД
Cost Kruskal(int num_vertices, Edges& edges, Edges& mst) {
  Cost total_cost = 0;
  mst.clear();

  // Создаём лес непересекающихся множеств (MAKESET для всех вершин)
  DisjointSets dsu(num_vertices);

  // Сортируем рёбра по неубыванию веса
  sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
    return a.cost < b.cost;
  });

  // Проходим по рёбрам и строим остовное дерево
  for (const Edge& e : edges) {
    if (dsu.FindSet(e.from) != dsu.FindSet(e.to)) {
      mst.push_back(e);
      total_cost += e.cost;
      dsu.Union(e.from, e.to);
    }
  }

  return total_cost;
}

// Вывод графа и остовного дерева в формате DOT для Graphviz
void PrintDot(ostream& os, const Edges& edges, const Edges& mst) {
  set<Edge> mst_edges(mst.begin(), mst.end());

  os << "graph G {" << endl;
  for (const Edge& edge : edges) {
    os << "  " << edge.from << " -- " << edge.to
       << " [label=\"" << edge.cost << "\"";
    if (mst_edges.count(edge)) {
      os << ", color=red, penwidth=2.0";
    }
    os << "];" << endl;
  }
  os << "}" << endl;
}

int main() {
  // Граф из лекции (Часть 5, слайд 5), вершины 0..10 (в лекции 1..11)
  int num_vertices = 11;
  Edges edges = {
    {5, 6, -3}, {0, 2, -2}, {0, 1, 0},  {1, 3, 1},  {4, 5, 1},
    {6, 8, 3},  {2, 3, 4},  {3, 6, 4},  {3, 5, 5},  {6, 7, 6},
    {6, 9, 7},  {9, 10, 8}, {8, 9, 9},  {0, 3, 10}, {8, 10, 11}
  };

  Edges mst;
  Cost total_cost = Kruskal(num_vertices, edges, mst);

  // Вывод результирующего дерева на экран
  cout << "Ребра минимального остовного дерева:" << endl;
  for (const Edge& e : mst) {
    cout << e.from << " -- " << e.to << " (вес " << e.cost << ")" << endl;
  }
  cout << "Суммарный вес МОД: " << total_cost << endl;

  // Запись DOT-описания в файл для визуализации в GraphvizOnline
  ofstream dot_out("mst.dot");
  PrintDot(dot_out, edges, mst);

  return 0;
}
