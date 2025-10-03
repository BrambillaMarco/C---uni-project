#ifndef DIRECTED_GRAPH_HPP
#define DIRECTED_GRAPH_HPP

#include <iostream>
#include <cassert>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <iterator> // std::forward_iterator_tag
#include <cstddef>  // std::ptrdiff_t


/**
 * @class DirectedGraph
 * @brief Implementazione di un grafo diretto utilizzando una matrice di adiacenza.
 *
 * Questa classe template fornisce una implementazione di base di un grafo diretto,
 * dove i nodi possono essere di qualsiasi tipo specificato dal parametro template T.
 * Utilizza una matrice di adiacenza per rappresentare gli archi tra i nodi.
 *
 * @tparam T Tipo degli identificatori dei nodi.
 */
template <typename T>
class DirectedGraph {
private:
    bool** _adjacencyMatrix; ///< Matrice di adiacenza per rappresentare gli archi.
    T** _nodeIdentifiers; ///< Array di puntatori a T per gli identificatori dei nodi.
    int _capacity; ///< Capacità massima di nodi nel grafo.
    int _numNodes; ///< Numero attuale di nodi nel grafo.


    /**
     * @brief Inizializza le risorse necessarie per il grafo.
     * 
     * Alloca la memoria per la matrice di adiacenza e l'array degli identificatori dei nodi.
     * In caso di fallimento nell'allocazione, pulisce le risorse allocate fino a quel momento
     * e rilancia l'eccezione.
     */
    void initialize() {
        _adjacencyMatrix = new bool*[_capacity];
        _nodeIdentifiers = new T*[_capacity];
        for (int i = 0; i < _capacity; ++i) {
            _adjacencyMatrix[i] = nullptr; 
            _nodeIdentifiers[i] = nullptr; 
        }

        try {
            for (int i = 0; i < _capacity; ++i) {
                _adjacencyMatrix[i] = new bool[_capacity];
                // Inizializza tutti gli elementi della riga a false
                std::fill_n(_adjacencyMatrix[i], _capacity, false);
            }
        } catch (...) {
            clean();
            throw; // Rilancia l'eccezione 
        }
    }


    /**
     * @brief Pulisce le risorse allocate dal grafo.
     * 
     * Dealloca la memoria utilizzata dalla matrice di adiacenza e dagli identificatori dei nodi.
     * Imposta i puntatori a nullptr dopo la loro deallocazione.
     */
    void clean() {
        if (_adjacencyMatrix) {
            for (int i = 0; i < _capacity; ++i) {
                delete[] _adjacencyMatrix[i];
                _adjacencyMatrix[i] = nullptr;
            }
            delete[] _adjacencyMatrix;
            _adjacencyMatrix = nullptr;
        }
        if (_nodeIdentifiers) {
            for (int i = 0; i < _capacity; ++i) {
                delete _nodeIdentifiers[i];
                _nodeIdentifiers[i] = nullptr;
            }
            delete[] _nodeIdentifiers;
            _nodeIdentifiers = nullptr;
        }
    }

public:
    /**
     * @brief Costruttore del grafo diretto con una capacità specificata.
     * @param capacity Capacità massima del grafo.
     */
    explicit DirectedGraph(int capacity)
        : _capacity(capacity), _numNodes(0) {
        initialize(); 
    }


    /**
     * @brief Distruttore del grafo diretto.
     */
    ~DirectedGraph() {
        clean();
    }


    /**
     * @brief Funzione d'appoggio che scambia il contenuto di questo grafo con un altro. 
     * @param other Riferimento al grafo con cui effettuare lo scambio.
     */
    void swap(DirectedGraph& other) {
        std::swap(_capacity, other._capacity);
        std::swap(_numNodes, other._numNodes);
        std::swap(_adjacencyMatrix, other._adjacencyMatrix);
        std::swap(_nodeIdentifiers, other._nodeIdentifiers);
    }


    /**
     * @brief Costruttore di copia.
     * 
     * Crea una nuova istanza del grafo copiando i dati da un altro grafo. Questo include
     * la copia della matrice di adiacenza e degli identificatori dei nodi.
     *
     * @param other Il grafo da cui copiare i dati.
     */
    DirectedGraph(const DirectedGraph& other)
        : DirectedGraph(other._capacity) { // Initialize via delegating constructor
        for (int i = 0; i < other._numNodes; ++i) {
            _nodeIdentifiers[i] = new T(*other._nodeIdentifiers[i]);
            for (int j = 0; j < other._capacity; ++j) {
                _adjacencyMatrix[i][j] = other._adjacencyMatrix[i][j];
            }
        }
        _numNodes = other._numNodes;
    }


    /**
     * @brief Operatore di assegnazione.
     * 
     * Sostituisce il contenuto di questo grafo con i dati di un altro grafo. Utilizza
     * l'approccio con le swap come visto a lezione per una gestione 
     * efficiente delle risorse.
     *
     * @param other Il grafo da cui copiare i dati.
     * @return Un riferimento a questo grafo dopo la copia dei dati.
     */
    DirectedGraph& operator=(DirectedGraph other) {
        swap(other);
        return *this;
    }


    /**
     * @brief Aggiunge un nodo al grafo.
     * 
     * Aggiunge un nuovo nodo al grafo utilizzando l'identificatore specificato. Se il
     * grafo ha già raggiunto la sua capacità massima o se il nodo esiste già, l'operazione
     * fallirà.
     *
     * @param identifier L'identificatore del nuovo nodo.
     * @return true se il nodo è stato aggiunto con successo, altrimenti false.
     */
    bool addNode(const T& identifier) {
        if (_numNodes >= _capacity) {
            std::cerr << "Capacità del grafo raggiunta, non si possono più aggiungere nodi." << std::endl;
            return false;
        }
        for (int i = 0; i < _numNodes; ++i) {
            if (*_nodeIdentifiers[i] == identifier) {
                return false; // Nodo già esistente
            }
        }
        _nodeIdentifiers[_numNodes] = new T(identifier); // Alloca e copia l'identificatore
        _numNodes++;
        return true;
    }


    /**
     * @brief Rimuove un nodo dal grafo.
     * 
     * Rimuove un nodo dal grafo dato il suo identificatore. Se il nodo non esiste,
     * l'operazione fallirà.
     *
     * @param identifier L'identificatore del nodo da rimuovere.
     * @return true se il nodo è stato rimosso con successo, altrimenti false.
     */
    bool removeNode(const T& identifier) {
        int index = findNodeIndex(identifier);
        if (index == -1) return false; // Nodo non trovato

        delete _nodeIdentifiers[index]; // Dealloca il nodo
        _nodeIdentifiers[index] = nullptr;

        for (int i = index; i < _numNodes - 1; ++i) {
            _nodeIdentifiers[i] = _nodeIdentifiers[i + 1];
        }
        _nodeIdentifiers[_numNodes - 1] = nullptr; // Pulisce l'ultimo elemento

        // Aggiorna la matrice di adiacenza per le righe
        for (int i = index; i < _numNodes - 1; ++i) {
            for (int j = 0; j < _capacity; ++j) {
                _adjacencyMatrix[i][j] = _adjacencyMatrix[i + 1][j];
            }
        }

        // Aggiorna la matrice di adiacenza per le colonne
        for (int i = 0; i < _numNodes; ++i) {
            for (int j = index; j < _numNodes - 1; ++j) {
                _adjacencyMatrix[i][j] = _adjacencyMatrix[i][j + 1];
            }
        }

        _numNodes--; // Decrementa il numero di nodi dopo aver aggiornato la matrice
        return true;
    }


    /**
     * @brief Aggiunge un arco tra due nodi.
     * 
     * Aggiunge un arco diretto dal nodo "from" al nodo "to". Se uno dei nodi non esiste
     * o se l'arco esiste già, l'operazione fallirà.
     *
     * @param from L'identificatore del nodo di partenza dell'arco.
     * @param to L'identificatore del nodo di arrivo dell'arco.
     * @return true se l'arco è stato aggiunto con successo, altrimenti false.
     */
    bool addEdge(const T& from, const T& to) {
        int fromIndex = findNodeIndex(from);
        int toIndex = findNodeIndex(to);
        if (fromIndex == -1 || toIndex == -1) return false; // Nodo non esistente
        if (_adjacencyMatrix[fromIndex][toIndex]) return false; // Arco già esistente
        _adjacencyMatrix[fromIndex][toIndex] = true;
        return true;
    }


    /**
     * @brief Rimuove un arco tra due nodi.
     * 
     * Rimuove un arco diretto dal nodo "from" al nodo "to". Se uno dei nodi non esiste
     * o se l'arco non esiste, l'operazione fallirà.
     *
     * @param from L'identificatore del nodo di partenza dell'arco.
     * @param to L'identificatore del nodo di arrivo dell'arco.
     * @return true se l'arco è stato rimosso con successo, altrimenti false.
     */
    bool removeEdge(const T& from, const T& to) {
        int fromIndex = findNodeIndex(from);
        int toIndex = findNodeIndex(to);
        if (fromIndex == -1 || toIndex == -1) return false; // Nodo non esistente
        if (!_adjacencyMatrix[fromIndex][toIndex]) return false; // Arco non esistente
        _adjacencyMatrix[fromIndex][toIndex] = false;
        return true;
    }


    /**
     * @brief Ottiene il numero attuale di nodi nel grafo.
     * @return Il numero di nodi nel grafo.
     */
    int getNumNodes() const {
        return _numNodes;
    }


    /**
     * @brief Ottiene il numero attuale di archi nel grafo.
     * @return Il numero di archi nel grafo.
     */
    int getNumEdges() const {
        int count = 0;
        for (int i = 0; i < _numNodes; ++i) {
            for (int j = 0; j < _numNodes; ++j) {
                if (_adjacencyMatrix[i][j]) {
                    ++count;
                }
            }
        }
        return count;
    }


    /**
     * @brief Verifica l'esistenza di un nodo nel grafo.
     * 
     * Controlla se un nodo con l'identificatore specificato esiste nel grafo.
     *
     * @param identifier L'identificatore del nodo da cercare.
     * @return true se il nodo esiste nel grafo, altrimenti false.
     */
    bool existsNode(const T& identifier) const {
        return findNodeIndex(identifier) != -1;
    }


    /**
     * @brief Verifica l'esistenza di un arco nel grafo.
     * 
     * Controlla se esiste un arco diretto dal nodo "from" al nodo "to".
     *
     * @param from L'identificatore del nodo di partenza dell'arco.
     * @param to L'identificatore del nodo di arrivo dell'arco.
     * @return true se l'arco esiste nel grafo, altrimenti false.
     */
    bool existsEdge(const T& from, const T& to) const {
        int fromIndex = findNodeIndex(from);
        int toIndex = findNodeIndex(to);
        return fromIndex != -1 && toIndex != -1 && _adjacencyMatrix[fromIndex][toIndex];
    }


    /**
     * @class const_iterator
     * @brief Iteratore costante per navigare tra i nodi del grafo.
     * 
     * Fornisce un meccanismo per iterare sui nodi del grafo in modo costante, impedendo
     * la modifica dei nodi attraversati.
     */
    class const_iterator {
    public:
        typedef std::forward_iterator_tag iterator_category;
        typedef T                         value_type;
        typedef ptrdiff_t                 difference_type;
        typedef const T*                  pointer;
        typedef const T&                  reference;

    private:
        const T** _current; ///< Puntatore al puntatore corrente all'array di identificatori dei nodi.

        /**
         * @brief Costruttore privato di inizializzazione usato dalla classe container.
         * @param ptr Puntatore all'array di identificatori dei nodi.
         */
        explicit const_iterator(const T** ptr) : _current(ptr) {}

    public:
        /**
         * @brief Costruttore di default.
         */
        const_iterator() : _current(nullptr) {}


        /**
         * @brief Costruttore di copia.
         * @param other Un altro const_iterator da copiare.
         */
        const_iterator(const const_iterator &other) : _current(other._current) {}


        /**
         * @brief Operatore di assegnazione.
         * @param other Un altro const_iterator da assegnare a questo.
         * @return Riferimento a questo iteratore dopo l'assegnazione.
         */
        const_iterator& operator=(const const_iterator &other) {
            _current = other._current;
            return *this;
        }


        /**
         * @brief Distruttore.
         */
        ~const_iterator() {}


        /**
         * @brief Dereferenzia l'iteratore.
         * @return Riferimento costante al dato puntato dall'iteratore.
         */
        reference operator*() const {
            return **_current;
        }


        /**
         * @brief Accesso ai membri attraverso l'iteratore.
         * @return Puntatore costante al dato puntato dall'iteratore.
         */
        pointer operator->() const {
            return *_current;
        }


        /**
         * @brief Incremento postfisso dell'iteratore.
         * @return Un iteratore al nodo corrente prima dell'incremento.
         */
        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++_current;
            return temp;
        }


        /**
         * @brief Incremento prefisso dell'iteratore.
         * @return Riferimento a questo iteratore dopo l'incremento.
         */
        const_iterator& operator++() {
            ++_current;
            return *this;
        }


        /**
         * @brief Confronta questo iteratore con un altro per uguaglianza.
         * @param other Iteratore con cui effettuare il confronto.
         * @return true se i due iteratori sono uguali, altrimenti false.
         */
        bool operator==(const const_iterator &other) const {
            return _current == other._current;
        }


        /**
         * @brief Confronta questo iteratore con un altro per disuguaglianza.
         * @param other Iteratore con cui effettuare il confronto.
         * @return true se i due iteratori sono diversi, altrimenti false.
         */
        bool operator!=(const const_iterator &other) const {
            return _current != other._current;
        }

        // La classe DirectedGraph deve essere dichiarata friend per accedere al costruttore privato
        friend class DirectedGraph<T>;
    };


    /**
     * @brief Ottiene l'iteratore all'inizio dell'insieme dei nodi.
     * @return Un iteratore costante alla prima posizione dell'array di nodi.
     */
    const_iterator begin() const {
     return const_iterator(const_cast<const T**>(_nodeIdentifiers));
    }


    /**
     * @brief Ottiene l'iteratore alla fine dell'insieme dei nodi.
     * @return Un iteratore costante alla posizione successiva all'ultimo nodo dell'array di nodi.
     */
    const_iterator end() const {
        return const_iterator(const_cast<const T**>(_nodeIdentifiers + _numNodes));
    }


private:
    /**
     * @brief Trova l'indice di un nodo nel grafo dato il suo identificatore.
     * @param identifier Identificatore del nodo da cercare.
     * @return L'indice del nodo se trovato, -1 altrimenti.
     */
    int findNodeIndex(const T& identifier) const {
        for (int i = 0; i < _numNodes; ++i) {
            if (*_nodeIdentifiers[i] == identifier) {
                return i;
            }
        }
        return -1;
    }
};

#endif // DIRECTED_GRAPH_HPP    