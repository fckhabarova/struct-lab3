#include "graph.hpp"
#include <iostream>
#include <limits>

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    
    int n, m, A, B;
    
    std::cout << "Поиск вершин на всех путях" << std::endl;
    
    std::cout << "\nВведите количество вершин: ";
    std::cin >> n;
    
    std::cout << "Введите количество рёбер: ";
    std::cin >> m;
    
    Graph g(n);
    
    std::cout << "\nВведите рёбра (формат: u v):" << std::endl;
    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;
        g.addEdge(u, v);
    }
    
    std::cout << "\nВведите начальную вершину A: ";
    std::cin >> A;
    
    std::cout << "Введите конечную вершину B: ";
    std::cin >> B;
    
    g.printGraph();
    g.printResult(A, B);
    
    return 0;
}
