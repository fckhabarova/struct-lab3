#include "graph.hpp"

Graph::Graph(int vertices) : n(vertices), adj(vertices) {}

void Graph::addEdge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
}

bool Graph::hasPath(int start, int end, int blockedVertex) {
    if (start == end) return true;
    
    std::vector<bool> visited(n, false);
    std::queue<int> q;
    
    q.push(start);
    visited[start] = true;
    
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        
        for (int neighbor : adj[curr]) {
            if (neighbor == blockedVertex) continue;
            if (!visited[neighbor]) {
                if (neighbor == end) return true;
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    return false;
}

void Graph::findAllPathsDFS(int curr, int end, std::vector<bool>& visited,
                             std::vector<int>& path, std::vector<std::vector<int>>& allPaths) {
    if (curr == end) {
        allPaths.push_back(path);
        return;
    }
    
    for (int next : adj[curr]) {
        if (!visited[next]) {
            visited[next] = true;
            path.push_back(next);
            findAllPathsDFS(next, end, visited, path, allPaths);
            path.pop_back();
            visited[next] = false;
        }
    }
}

std::vector<std::vector<int>> Graph::getAllPaths(int A, int B) {
    std::vector<std::vector<int>> allPaths;
    std::vector<bool> visited(n, false);
    std::vector<int> path;
    
    path.push_back(A);
    visited[A] = true;
    findAllPathsDFS(A, B, visited, path, allPaths);
    
    return allPaths;
}

std::vector<int> Graph::findVerticesOnAllPaths(int A, int B) {
//находим все пути
    std::vector<std::vector<int>> allPaths = getAllPaths(A, B);
    
    if (allPaths.empty()) {
        return {}; // нет путей
    }
    
    if (allPaths.size() == 1) {
//если только один путь, все вершины на нём
        std::vector<int> result;
        for (int v : allPaths[0]) {
            if (v != A && v != B) {
                result.push_back(v);
            }
        }
        return result;
    }
    
//вершины, которые есть во всех путях
    std::set<int> commonVertices;
    
//первый путь как основа
    for (int v : allPaths[0]) {
        if (v != A && v != B) {
            commonVertices.insert(v);
        }
    }
    
//пересекаем с остальными путями
    for (size_t i = 1; i < allPaths.size(); i++) {
        std::set<int> currentPath;
        for (int v : allPaths[i]) {
            if (v != A && v != B) {
                currentPath.insert(v);
            }
        }
        
//оставляем вершины, которые есть в текущем пути
        for (auto it = commonVertices.begin(); it != commonVertices.end();) {
            if (currentPath.find(*it) == currentPath.end()) {
                it = commonVertices.erase(it);
            } else {
                ++it;
            }
        }
    }
    
    return std::vector<int>(commonVertices.begin(), commonVertices.end());
}

void Graph::printResult(int A, int B) {
    std::cout << "Поиск вершин, лежащих на всех путях" << std::endl;
    
//все пути
    std::vector<std::vector<int>> allPaths = getAllPaths(A, B);
    
    if (allPaths.empty()) {
        std::cout << "\n Нет путей между вершинами " << A << " и " << B << "!" << std::endl;
        return;
    }
    
//вывод все пути
    std::cout << "\n Ввсе пути из " << A << " в " << B << ":" << std::endl;
    for (size_t i = 0; i < allPaths.size(); i++) {
        std::cout << "   Путь " << i + 1 << ": ";
        for (size_t j = 0; j < allPaths[i].size(); j++) {
            std::cout << allPaths[i][j];
            if (j < allPaths[i].size() - 1) std::cout << " → ";
        }
        std::cout << std::endl;
    }
    
//вершины на всех путях
    std::vector<int> result = findVerticesOnAllPaths(A, B);
    
    std::cout << "\n Результат:" << std::endl;
    if (result.empty()) {
        std::cout << "   Нет вершин (кроме A и B), которые есть во всех путях." << std::endl;
    } else {
        std::cout << "   Вершины, которые лежат на каждом пути из " << A << " в " << B << ":" << std::endl;
        for (int v : result) {
            std::cout << "   🔹 Вершина " << v << std::endl;
        }
    }
    std::cout << std::endl;
}

void Graph::printGraph() {
    std::cout << "\nГраф (список смежности):" << std::endl;
    for (int i = 0; i < n; i++) {
        std::cout << "  " << i << " → ";
        for (int v : adj[i]) {
            std::cout << v << " ";
        }
        std::cout << std::endl;
    }
}
