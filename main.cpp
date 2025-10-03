#include "directed-graph.hpp"
#include <iostream>
#include <cassert>

struct CustomNode {
    int id;
    std::string name;

    // Costruttore parametrico per inizializzare i membri
    CustomNode(int id, const std::string& name) : id(id), name(name) {}

    // Costruttore di copia
    CustomNode(const CustomNode& other) : id(other.id), name(other.name) {}

    // Operatore di assegnazione
    CustomNode& operator=(const CustomNode& other) {
        if (this != &other) { // Check per l'auto-assegnazione
            id = other.id;
            name = other.name;
        }
        return *this;
    }

    ~CustomNode() {}

    // Operatore di uguaglianza per confrontare due nodi
    bool operator==(const CustomNode& other) const {
        return id == other.id && name == other.name; // Confronta sia id che name
    }

};

int main() {
    // Test con int.
    DirectedGraph<int> intGraph(5);

    // Test aggiunta nodi.
    assert(intGraph.addNode(1));
    assert(intGraph.addNode(2));
    assert(intGraph.addNode(3));
    assert(!intGraph.addNode(2)); // Dovrebbe fallire, nodo già presente.

    // Test aggiunta archi.
    assert(intGraph.addEdge(1, 2));
    assert(intGraph.addEdge(2, 3));
    assert(!intGraph.addEdge(1, 2)); // Dovrebbe fallire, arco già presente.
    assert(!intGraph.addEdge(3, 4)); // Dovrebbe fallire, nodo non presente.

    // Test rimozione nodi.
    assert(intGraph.removeNode(3));
    assert(!intGraph.removeNode(4)); // Dovrebbe fallire, nodo non presente.

    // Test esistenza nodi e archi.
    assert(intGraph.existsNode(1));
    assert(!intGraph.existsNode(4));
    assert(!intGraph.existsEdge(1, 3));
    assert(intGraph.existsEdge(1, 2));

    // Test iterazione sui nodi.
    DirectedGraph<int>::const_iterator it = intGraph.begin();
    while (it != intGraph.end()) {
        std::cout << "Node identifier: " << *it << std::endl;
        ++it;
    }

    // Test con CustomNode.
    DirectedGraph<CustomNode> customGraph(5);

    CustomNode n1(1, "Node1");
    CustomNode n2(2, "Node2");
    CustomNode n3(3, "Node3");
    CustomNode n4(4, "Node4");

    // Test aggiunta nodi custom.
    assert(customGraph.addNode(n1));
    assert(customGraph.addNode(n2));
    assert(customGraph.addNode(n3));
    assert(!customGraph.addNode(n2)); // Dovrebbe fallire.

    // Test aggiunta archi custom.
    assert(customGraph.addEdge(n1, n2));
    assert(customGraph.addEdge(n2, n3));
    assert(!customGraph.addEdge(n1, n2)); // Dovrebbe fallire.
    assert(!customGraph.addEdge(n3, n4)); // Dovrebbe fallire.

    // Test rimozione nodi custom.
    assert(customGraph.removeNode(n3));
    assert(!customGraph.removeNode(n4)); // Dovrebbe fallire.

    // Test esistenza nodi e archi custom.
    assert(customGraph.existsNode(n1));
    assert(!customGraph.existsNode(n4));
    assert(!customGraph.existsEdge(n1, n3));
    assert(customGraph.existsEdge(n1, n2));

    std::cout << "All tests passed successfully!" << std::endl;

    return 0;
}
