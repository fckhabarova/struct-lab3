#pragma once
#include <vector>
#include <iostream>
#include <queue>
#include <set>

class Graph {
private:
    int n; // кол вершин
    std::vector<std::vector<int>> adj; // список смежности
    
//рекурсивный поиск всех путей с возвратом
    void findAllPathsDFS(int curr, int end, std::vector<bool>& visited,
                         std::vector<int>& path, std::vector<std::vector<int>>& allPaths);
    
public:
    Graph(int vertices);
    
    void addEdge(int u, int v);
    
//проверка существования пути
    bool hasPath(int start, int end, int blockedVertex = -1);
    
//все пути между A и B
    std::vector<std::vector<int>> getAllPaths(int A, int B);
    
//вершины, которые есть в каждом пути
    std::vector<int> findVerticesOnAllPaths(int A, int B);
    
    void printResult(int A, int B);
    
    void printGraph();
};
